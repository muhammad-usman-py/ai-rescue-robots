# Reverse-engineering the finished program

Start with behavior, then connect it to the implementation. Do not begin by trying
to memorize the 1,200+ source lines.

## 1. Trace the smallest complete rescue

Use tests/fixtures/same_location.txt. The robot and request start at the same
charging location. Battery is sufficient; work duration is one tick.

```sh
./rescue_sim --interactive tests/fixtures/same_location.txt --output output/walkthrough
```

Type state, then alternate step and state. Read the matching CSV rows.

| Tick | What happens | Main function responsible |
| --- | --- | --- |
| 0 | Request becomes pending; robot receives assignment; no work yet | Simulation::step, Dispatcher::assign |
| 1 | Robot enters PERFORMING; request enters IN_PROGRESS; first arrival recorded | Simulation::advance, arrive |
| 2 | One work step consumes 2 battery; request completes; robot starts recharge state | advance, consume, sendToCharger |
| 3 | Recharge adds the missing 2 energy; robot becomes AVAILABLE | advance |
| 4-7 | Idle ticks still run; horizon is 8 | step |

Now switch to fractional_crossing.txt: cost 2.5 and speed 2 gives two movement
ticks, then one work tick. offline_work.txt adds a pause/reassignment without
losing prior work. This is easier to inspect than the full 60-request case.

## 2. Follow data ownership

Read types.h, then robot.h and rescue_request.h. Separate external IDs from array
indexes. In scenario_loader.cpp find where IDs become indexes. Read array.h's
reset/destructor/swap, Environment's node cleanup, and Scenario's transactional
swap. Explain which object deletes each allocation and why copying is disabled.

## 3. Follow one shortest-path decision

Read pathfinder.cpp: initialize distances, pick an unvisited minimum, relax open
neighbors, store predecessors, reconstruct a path. Compare its result with the
Floyd-Warshall oracle in tests/test_core.cpp. Then inspect chargerPaths: multiple
chargers start at distance zero, giving reserve distances to every vertex.

## 4. Follow dispatch

Read pending_queue.cpp, then Dispatcher::assign. Explain urgency order, FIFO,
unreachable-head skipping, capability filtering, charger reserve, and distance/ID
ties. Find both writes that establish ownership: request.assignedRobotIndex and
robot.requestIndex. Explain how a robot selected once stops being a candidate.

## 5. Follow time and interruptions

Read Simulation::step, then applyEvent, advance, move, arrive and release. Observe
why an already-started edge can finish after BLOCK, why offline release keeps
partial-edge progress, and how a changed environment revision invalidates a route.
Read checkInvariants to learn what must remain true after every tick.

## 6. Explain evidence

Read event_logger.cpp and statistics.cpp, then independently calculate one robot's
movement and battery consumption from its MOVE/WORK/RECHARGE rows. Compare with the
summary. Explain why execution_seconds differs but event logs do not.

## Questions every teammate should be able to answer

- Why arrays for records, linked lists for neighbors, and five FIFO queues?
- Why does Dijkstra work here, and why not BFS for weighted routes?
- What changes when a station fails during work or a road closes during travel?
- Where are invalid input, duplicate completion and double assignment prevented?
- Why can some valid scenarios finish with unresolved requests?
- What are the dominant time/space costs, and what would a heap improve?

After everyone understands these paths, divide demo/review ownership across input
and environment, routing and coordination, and simulation and evidence. Each person
should still be able to explain the complete program.
