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

## Build without CMake

Run commands from the project folder, the folder containing `src` and `data`.
The source uses named integer constants for states and categories, with no enum
or custom namespace declarations. Standard library names still use `std::`.

### Windows with Visual Studio installed

Install the **Desktop development with C++** workload if the compiler is missing.
Open **Developer Command Prompt for Visual Studio**, then:

```bat
cd /d "C:\path\to\ai-rescue-robots"
cl /EHsc /std:c++17 src\*.cpp /Fe:rescue_sim.exe
rescue_sim.exe --run data\scenario_provided.txt
```

To use VS Code, run `code .` from that Developer Command Prompt. Open a new
**Command Prompt** terminal in VS Code and use the same `cl` and run commands.
VS Code is the editor; Visual Studio supplies the compiler. If `cl` is not
recognized, reopen the Developer Command Prompt rather than a regular terminal.

### Windows PowerShell with g++ already installed

```powershell
cd "C:\path\to\ai-rescue-robots"
$sources = (Get-ChildItem src\*.cpp).FullName
g++ -std=c++17 $sources -o rescue_sim.exe
.\rescue_sim.exe --run data\scenario_provided.txt
```

### Linux or MSYS2 Bash with g++

```sh
g++ -std=c++17 src/*.cpp -o rescue_sim
./rescue_sim --run data/scenario_provided.txt
```

Build all `src/*.cpp` files together. Do not compile just main.cpp or include
tests/test_core.cpp in the application; that file has a separate main function.

The direct GCC build and regression suite were tested on Linux. Windows/MSVC
commands are provided for the team's machine but were not tested here.
The simulator requires C++17 and no external C++ libraries. Python is only needed
for the optional test/benchmark scripts.

### Optional CMake build

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Use `./build/rescue_sim` on Linux or `build\Release\rescue_sim.exe` with the
Visual Studio generator. CMake is optional and was not tested in this environment.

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

1. [Simplified file explanations and running guide](docs/SIMPLIFIED_GUIDE.md) ([PDF](docs/SIMPLIFIED_GUIDE.pdf))
2. [Reverse-engineering walkthrough](docs/REVERSE_ENGINEERING.md)
3. [File guide](docs/FILE_GUIDE.md)
4. [Exact simulation policies](docs/DESIGN.md)
5. [Input format and limits](docs/INPUT_FORMAT.md)
6. [Output schema](docs/OUTPUT_FORMAT.md)
7. [Project report](report.pdf) ([editable text](docs/REPORT.md))
8. [Measured benchmark data](output/performance.csv)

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
