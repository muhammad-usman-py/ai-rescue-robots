#!/usr/bin/env python3
"""Black-box oracle: replay logs, independently recompute eligible assignments.
Python is test tooling only; the simulator and its core structures are C++.
"""
import csv
import heapq
import math
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EXE = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / 'build/rescue_sim'

def read_scenario(path):
    lines = [line.split() for line in path.read_text().splitlines()
             if line.strip() and not line.lstrip().startswith('#')]
    params, sections = {}, {}
    index = 1
    while lines[index][0] == 'PARAM':
        params[lines[index][1]] = float(lines[index][2]); index += 1
    for section in ('LOCATIONS', 'CONNECTIONS', 'ROBOTS', 'REQUESTS', 'EVENTS'):
        assert lines[index][0] == section
        count = int(lines[index][1]); index += 1
        sections[section] = lines[index:index + count]; index += count
    assert lines[index] == ['END']
    return params, sections

def near(a, b):
    assert math.isclose(float(a), float(b), rel_tol=1e-8, abs_tol=1e-7), (a, b)

def verify(path, prefix):
    params, s = read_scenario(path)
    locations = {int(row[0]): {'type': row[2], 'online': True} for row in s['LOCATIONS']}
    roads = {int(row[0]): [int(row[1]), int(row[2]), float(row[3]), row[4] == 'OPEN'] for row in s['CONNECTIONS']}
    robots = {int(row[0]): {'location': int(row[1]), 'cap': row[2], 'max': float(row[3]),
              'battery': float(row[4]), 'state': 'AVAILABLE', 'request': -1, 'edge': -1,
              'edge_left': 0, 'destination': -1, 'distance': 0, 'consumed': 0, 'recharged': 0,
              'actions': {}, 'work': 0, 'charge': 0, 'travel': 0} for row in s['ROBOTS']}
    requests = {int(row[0]): {'time': int(row[1]), 'location': int(row[2]), 'category': row[3],
                'urgency': int(row[4]), 'remaining': int(row[5]), 'state': 'FUTURE', 'robot': -1,
                'arrival': None, 'completed': None, 'assignments': 0, 'releases': 0} for row in s['REQUESTS']}
    queues = {i: [] for i in range(1, 6)}
    previous_tick = -1
    conflicts = 0

    def distances(source):
        dist = {source: 0}; heap = [(0, source)]
        while heap:
            cost, u = heapq.heappop(heap)
            if cost != dist[u]: continue
            for a, b, weight, opened in roads.values():
                if not opened or u not in (a, b): continue
                v = b if a == u else a
                candidate = cost + weight
                if candidate < dist.get(v, math.inf):
                    dist[v] = candidate; heapq.heappush(heap, (candidate, v))
        return dist

    def candidates(q):
        reserve = min((cost for lid, cost in distances(q['location']).items()
                       if locations[lid]['type'] == 'CHARGING' and locations[lid]['online']), default=math.inf)
        answer = []
        for rid, robot in robots.items():
            if robot['state'] != 'AVAILABLE' or robot['request'] != -1: continue
            if robot['cap'] not in ('GENERAL', q['category']): continue
            cost = distances(robot['location']).get(q['location'], math.inf)
            energy = (cost + reserve) * params['battery_per_cost_unit'] + q['remaining'] * params['battery_per_work_step']
            if energy <= robot['battery'] + 1e-8: answer.append((cost, rid))
        return sorted(answer)

    with Path(str(prefix) + '_events.csv').open() as handle:
        for row in csv.DictReader(handle):
            tick, event = int(row['tick']), row['event']
            rid, qid, lid, road_id = (int(row[k]) for k in ('robot_id', 'request_id', 'location_id', 'road_id'))
            value = float(row['value'])
            assert tick >= previous_tick, 'Nonchronological log'
            previous_tick = tick
            robot, q = robots.get(rid), requests.get(qid)
            if event == 'ROBOT_STATE':
                assert robot['state'] == row['before'], row
                robot['state'] = row['after']
            elif event in ('BLOCK', 'UNBLOCK'):
                roads[road_id][3] = event == 'UNBLOCK'
            elif event in ('STATION_DOWN', 'STATION_UP'):
                locations[lid]['online'] = event == 'STATION_UP'
            elif event == 'SET_URGENCY':
                if q['state'] not in ('COMPLETED', 'FAILED') and q['urgency'] != int(value):
                    if q['state'] == 'PENDING':
                        queues[q['urgency']].remove(qid); queues[int(value)].append(qid)
                    q['urgency'] = int(value)
            elif event == 'REQUEST_ARRIVAL':
                assert q['state'] == 'FUTURE' and tick == q['time']
                q['state'] = 'PENDING'; queues[q['urgency']].append(qid)
            elif event == 'CONFLICT':
                conflicts += 1
            elif event == 'ASSIGN':
                expected = None
                for urgency in range(5, 0, -1):
                    for candidate_qid in queues[urgency]:
                        options = candidates(requests[candidate_qid])
                        if options:
                            expected = (candidate_qid, options[0]); break
                    if expected: break
                assert expected is not None and expected[0] == qid and expected[1][1] == rid, (path, row, expected)
                near(value, expected[1][0])
                assert q['robot'] == -1 and robot['request'] == -1
                queues[q['urgency']].remove(qid)
                q['robot'] = rid; q['state'] = 'ASSIGNED'; q['assignments'] += 1
                robot['request'] = qid
            elif event == 'RELEASE':
                assert q['robot'] == rid and robot['request'] == qid
                q['state'] = 'PENDING'; q['robot'] = -1; q['releases'] += 1
                queues[q['urgency']].append(qid); robot['request'] = -1
            elif event == 'ENTER_ROAD':
                a, b, weight, opened = roads[road_id]
                assert opened and robot['edge'] == -1 and robot['location'] in (a, b), row
                robot['edge'] = road_id; robot['edge_left'] = weight
                robot['destination'] = b if robot['location'] == a else a
            elif event in ('MOVE', 'MOVE_ROUNDOFF'):
                assert robot['state'] in ('TRAVELLING', 'RETURNING') and robot['edge'] == road_id, row
                if event == 'MOVE':
                    near(value, min(params['speed'], robot['edge_left']))
                    assert tick not in robot['actions'], 'Two actions per tick'
                    robot['actions'][tick] = event; robot['travel'] += 1
                robot['edge_left'] -= value; robot['distance'] += value
                energy = value * params['battery_per_cost_unit']
                robot['battery'] -= energy; robot['consumed'] += energy
            elif event == 'ARRIVE_VERTEX':
                near(robot['edge_left'], 0)
                assert robot['destination'] == lid
                robot['location'] = lid; robot['edge'] = -1
            elif event == 'TASK_START':
                assert q['robot'] == rid and robot['location'] == q['location'] and robot['edge'] == -1
                assert tick > q['time'] or q['assignments'] > 1
                q['state'] = 'IN_PROGRESS'
                if q['arrival'] is None: q['arrival'] = tick
            elif event == 'WORK':
                assert robot['state'] == 'PERFORMING' and q['state'] == 'IN_PROGRESS'
                assert robot['location'] == q['location'] and q['robot'] == rid and q['remaining'] > 0
                assert tick not in robot['actions']; robot['actions'][tick] = event
                q['remaining'] -= 1; robot['work'] += 1
                energy = params['battery_per_work_step']; robot['battery'] -= energy; robot['consumed'] += energy
            elif event == 'COMPLETE':
                assert q['remaining'] == 0 and q['completed'] is None and q['robot'] == rid
                q['completed'] = tick; q['state'] = 'COMPLETED'; q['robot'] = -1; robot['request'] = -1
            elif event == 'RECHARGE':
                assert robot['state'] == 'RECHARGING' and locations[lid]['type'] == 'CHARGING' and locations[lid]['online']
                assert robot['location'] == lid and tick not in robot['actions']
                near(value, min(params['recharge_per_step'], robot['max'] - robot['battery']))
                robot['actions'][tick] = event; robot['charge'] += 1
                robot['battery'] += value; robot['recharged'] += value
            if robot and float(row['battery']) >= 0:
                near(robot['battery'], row['battery'])
                assert -1e-7 <= robot['battery'] <= robot['max'] + 1e-7

    with Path(str(prefix) + '_summary.csv').open() as handle:
        summary = {row['metric']: float(row['value']) for row in csv.DictReader(handle)}
    assert summary['ticks_executed'] == params['max_steps']
    for state in ('FUTURE', 'PENDING', 'ASSIGNED', 'IN_PROGRESS', 'COMPLETED', 'FAILED'):
        assert summary[state] == sum(q['state'] == state for q in requests.values())
    assert summary['remaining'] == sum(q['state'] not in ('COMPLETED', 'FAILED') for q in requests.values())
    responses = [q['arrival'] - q['time'] for q in requests.values() if q['arrival'] is not None]
    near(summary['average_response_ticks'], sum(responses) / len(responses) if responses else 0)
    assert summary['max_response_ticks'] == max(responses, default=0)
    for metric, key in [('movement_cost', 'distance'), ('battery_consumed', 'consumed'), ('energy_recharged', 'recharged')]:
        near(summary[metric], sum(r[key] for r in robots.values()))
    assert summary['assignments'] == sum(q['assignments'] for q in requests.values())
    assert summary['releases'] == sum(q['releases'] for q in requests.values())
    assert summary['reassignments'] == sum(max(0, q['assignments'] - 1) for q in requests.values())
    assert summary['conflicts'] == conflicts
    online = {rid: True for rid in robots}; online_ticks = {rid: 0 for rid in robots}
    for tick in range(int(params['max_steps'])):
        for ev in s['EVENTS']:
            if int(ev[0]) == tick and ev[1] in ('ROBOT_ONLINE', 'ROBOT_OFFLINE'):
                online[int(ev[2])] = ev[1] == 'ROBOT_ONLINE'
        for rid in robots: online_ticks[rid] += int(online[rid])
    for rid, robot in robots.items():
        near(summary[f'robot_{rid}_final_battery'], robot['battery'])
        assert summary[f'robot_{rid}_online_ticks'] == online_ticks[rid]
        for key, metric in [('travel', 'travel_ticks'), ('work', 'work_ticks'), ('charge', 'charging_ticks')]:
            assert summary[f'robot_{rid}_{metric}'] == robot[key]
    near(summary['utilization'], sum(len(r['actions']) for r in robots.values()) / sum(online_ticks.values()) if sum(online_ticks.values()) else 0)
    if path.name == 'scenario_provided.txt':
        assert summary['COMPLETED'] == 60 and requests[9]['arrival'] >= 60
    if path.name == 'scenario_05_stress.txt': assert summary['COMPLETED'] == 120
    summary.pop('execution_seconds')
    return summary


def main():
    cases = sorted((ROOT / 'data').glob('*.txt')) + sorted((ROOT / 'tests/fixtures').glob('*.txt'))
    with tempfile.TemporaryDirectory() as temp:
        temp = Path(temp)
        for path in cases:
            summaries = []
            for run in range(2):
                prefix = temp / f'{path.stem}_{run}'
                result = subprocess.run([str(EXE), '--run', str(path), '--output', str(prefix)], capture_output=True, text=True)
                assert result.returncode == 0, (path, result.stderr)
                summaries.append(verify(path, prefix))
            assert summaries[0] == summaries[1]
            assert (temp / f'{path.stem}_0_events.csv').read_bytes() == (temp / f'{path.stem}_1_events.csv').read_bytes()
            print('PASS replay, selection oracle, determinism:', path.name)
        base = (ROOT / 'tests/fixtures/offline_work.txt').read_text()
        mutations = [
            base.replace('LOCATIONS 2', 'LOCATIONS 3'), base.replace('LOCATIONS 2', 'LOCATIONS -1'),
            base.replace('LOCATIONS 2', 'LOCATIONS 999999999'), base.replace('30 Building', '10 Building'),
            base.replace('7 10 30 1 OPEN', '7 10 999 1 OPEN'), base.replace('1 OPEN', '0 OPEN'),
            base.replace('1 OPEN', 'nan OPEN'), base.replace('1 OPEN', 'inf OPEN'),
            base.replace('1 OPEN', '1 CLOSED'), base.replace('GENERAL', 'ALIEN'),
            base.replace('100 100', '100 101'), base.replace('MEDICAL 5', 'MEDICAL 6'),
            base.replace('5 4', '5 0'), base.replace('42 0 30', '42 -1 30'),
            base.replace('3 ROBOT_OFFLINE 9', '16 ROBOT_OFFLINE 9'),
            base.replace('3 ROBOT_OFFLINE 9', '3 ROBOT_OFFLINE 99'),
            base.replace('3 ROBOT_OFFLINE 9', '3 STATION_DOWN 30'),
            base.replace('3 ROBOT_OFFLINE 9', '3 UNKNOWN 9'),
            base.replace('5 ROBOT_ONLINE 9', '5 ROBOT_ONLINE 9 3'),
            base.replace('END', ''), base + 'trailing data\n',
            base.replace('PARAM speed 1', 'PARAM max_steps 1'),
            base.replace('Charger', 'X' * 128), base.replace('PARAM speed 1', 'PARAM speed 1oops'),
            base.replace('7 10 30 1 OPEN', '7 10 30 1 OPEN extra'),
        ]
        for index, content in enumerate(mutations):
            path = temp / f'invalid_{index}.txt'; path.write_text(content)
            result = subprocess.run([str(EXE), '--validate', str(path)], capture_output=True, text=True)
            assert result.returncode == 1 and 'Input line' in result.stderr, (index, result.stdout, result.stderr)
            assert 'Sanitizer' not in result.stderr and 'runtime error:' not in result.stderr, result.stderr
        result = subprocess.run([str(EXE), '--run', str(temp / 'missing.txt')], capture_output=True, text=True)
        assert result.returncode == 1 and 'Cannot open' in result.stderr
        result = subprocess.run([str(EXE), '--invalid'], capture_output=True, text=True)
        assert result.returncode == 2
        # Full interactive run and state inspection must produce the same decisions.
        prefix = temp / 'interactive'
        result = subprocess.run([str(EXE), '--interactive', str(cases[0]), '--output', str(prefix)],
                                input='state\nstep\nstate\nrun\nquit\n', capture_output=True, text=True)
        assert result.returncode == 0 and 'NEXT_TICK 1' in result.stdout
        assert Path(str(prefix) + '_events.csv').read_bytes() == (temp / f'{cases[0].stem}_0_events.csv').read_bytes()
        verify(cases[0], prefix)
        # Early quit is explicitly a partial snapshot, not a completed run.
        partial = temp / 'partial'
        result = subprocess.run([str(EXE), '--interactive', str(cases[0]), '--output', str(partial)],
                                input='step\nquit\n', capture_output=True, text=True)
        assert result.returncode == 0
        rows = dict(list(csv.reader(Path(str(partial) + '_summary.csv').open()))[1:])
        assert rows['ticks_executed'] == '1'
        print(f'PASS {len(mutations)} malformed inputs, missing file, CLI, interactive equivalence and partial quit')
    print(f'PASS all {len(cases)} scenarios')

if __name__ == '__main__':
    main()
