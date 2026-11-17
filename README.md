# AI Rescue Robots

A complete C++17 command-line disaster-response simulator for FAST-NUCES
Islamabad, Data Structures Lab, Fall 2026. Implements the submitted Phase 1
architecture: student-owned arrays, linked adjacency lists, five FIFO urgency
queues, and array-based Dijkstra. **No STL containers are used in the C++ source.**

## What it does

Loads and validates external scenarios; dispatches capable, energy-feasible robots;
advances travel, work and charging in deterministic ticks; handles all seven
scheduled event types; reroutes or releases disrupted assignments; supports
single-step inspection; and writes chronological logs, final state and statistics.
The original six scenario files and reference documents are preserved.

The supplied scenario completes **60/60 requests over 250 ticks**. The required
stress case completes **120/120 over 500 ticks**. These are measured results for
these inputs, not a guarantee that arbitrary scenarios are solvable.

## Build

With g++ from the repository root (Linux, or a suitable Windows compiler shell):

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic src/*.cpp -o rescue_sim
./rescue_sim --run data/scenario_provided.txt --output output/provided
```

With CMake and a C++17 compiler:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Linux/single-configuration executable: `./build/rescue_sim`.
Windows/Visual Studio multi-configuration executable:

```powershell
.\build\Release\rescue_sim.exe --run data/scenario_provided.txt --output output/provided
```

In Visual Studio, use **Open a local folder** with the C++ and CMake components
installed. For a manually created console project, add **all files from src/**;
do not add tests/test_core.cpp to that same executable because it has its own
main function. Use the repository root as working directory or use absolute
scenario/output paths. VS Code also needs a configured C++ compiler.

GCC 14.2 on Linux was tested. CMake and Windows/MSVC were not available in the
execution environment; those build paths are supplied but not locally verified.
The simulator needs only the C++ standard library. Python 3 is optional test and
benchmark tooling; ReportLab is optional PDF-generation tooling.

## Commands

```sh
./rescue_sim --help
./rescue_sim --validate data/scenario_provided.txt
./rescue_sim --run data/scenario_05_stress.txt --output output/stress
./rescue_sim --interactive data/scenario_01_priority_ties.txt --output output/demo
```

Interactive commands: `step` advances one tick; `state` prints the map, robots and
requests; `run` finishes the horizon; `quit` writes a partial snapshot. An early
quit is distinguished by ticks_executed < max_steps in the summary.

Output prefix defaults to `output/run`; parent directories are created. Files:

- `<prefix>_events.csv`: chronological decisions/actions, state changes, energy.
- `<prefix>_summary.csv`: outcomes, response times, utilization, cost, resources,
  conflicts, releases, reassignments and execution time.
- `<prefix>_state.txt`: environment, robots and all requests at the final/partial tick.

Reusing a prefix overwrites its outputs. Input-file overwrite is rejected.
Exit codes: 0 success, 1 input/runtime/I/O failure, 2 invalid command line.
The logger reports write failures instead of silently claiming evidence was saved.

## Testing

The CMake test target includes C++ unit/integration tests; Python regression tests
are registered when Python 3 is available. Without CMake:

```sh
python tests/run_tests.py
python scripts/benchmark.py ./build/rescue_sim
```

Run tests before trusting changes. Verification includes 9,506 C++ assertions,
20 scenarios replayed by an independent Python oracle, 25 malformed inputs,
repeatable logs, interactive equivalence, partial quit, and sanitizer checks.
See [verification and limitations](docs/VERIFICATION.md).

## Where to start reading

1. [Reverse-engineering walkthrough](docs/REVERSE_ENGINEERING.md)
2. [File guide](docs/FILE_GUIDE.md)
3. [Exact simulation policies](docs/DESIGN.md)
4. [Input format and limits](docs/INPUT_FORMAT.md)
5. [Output schema](docs/OUTPUT_FORMAT.md)
6. [Project report](report.pdf) ([editable text](docs/REPORT.md))
7. [Measured benchmark data](output/performance.csv)

Original sources: [project brief](docs/reference/project-requirements.pdf) and
[submitted Phase 1 report](docs/reference/phase1-submitted.docx).

## Team and submission

| Member | Roll number |
| --- | --- |
| Muhammad Usman | 25i-2583 |
| Hammad Muddassir | 25i-2617 |
| Muhammad Hussnain | 25i-2156 |

Deadline in the brief: **26 November 2026**. Each member should understand the
whole program and verify the course rules before submission. The original Phase 1
archive contained the report/scenarios but no C++; this implementation was added
in Phase 2 with AI assistance. Instructor feedback has not been supplied.
