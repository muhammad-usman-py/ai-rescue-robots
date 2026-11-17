#!/usr/bin/env python3
"""Reproducible logged simulation benchmark; no timing claims without execution."""
import csv
from pathlib import Path
import platform
import statistics
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
exe = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root / 'build/rescue_sim'
rows = []
with tempfile.TemporaryDirectory() as temp:
    for case in sorted((root / 'data').glob('*.txt')):
        measurements = []
        for repeat in range(5):
            prefix = Path(temp) / 'run'
            subprocess.run([str(exe), '--run', str(case), '--output', str(prefix)], check=True, stdout=subprocess.DEVNULL)
            with Path(str(prefix) + '_summary.csv').open() as handle:
                result = {r['metric']: float(r['value']) for r in csv.DictReader(handle)}
            measurements.append(result['execution_seconds'])
        rows.append([case.name, int(result['locations']), int(result['connections']), int(result['robots']),
                     int(result['requests']), int(result['ticks_executed']), int(result['COMPLETED']),
                     statistics.median(measurements), min(measurements), max(measurements)])
(root / 'output').mkdir(exist_ok=True)
with (root / 'output/performance.csv').open('w', newline='') as handle:
    writer = csv.writer(handle)
    writer.writerow(['scenario', 'locations', 'roads', 'robots', 'requests', 'ticks', 'completed',
                     'median_seconds_5_runs', 'min_seconds', 'max_seconds'])
    writer.writerows(rows)
compiler = subprocess.run(['g++', '--version'], capture_output=True, text=True).stdout.splitlines()[0]
cpu = 'Unavailable'
if Path('/proc/cpuinfo').exists():
    cpu = next((line.split(':', 1)[1].strip() for line in Path('/proc/cpuinfo').read_text().splitlines()
                if line.startswith('model name')), cpu)
(root / 'output/benchmark_environment.txt').write_text(
    f'Platform: {platform.system()} {platform.machine()}\nCPU reported by host: {cpu}\n'
    f'Compiler: {compiler}\nBuild: -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror\n'
    'Five sequential logged runs per scenario; median/min/max of simulation-loop seconds.\n'
    'Includes tick invariant checks and event-log I/O; excludes parsing, final summary/state writes.\n'
    'Shared virtualized host; timings are illustrative, not a controlled hardware comparison.\n')
for row in rows:
    print(row[0], 'completed', row[6], 'median_seconds', f'{row[7]:.6f}')
