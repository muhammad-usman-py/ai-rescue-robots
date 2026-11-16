# AI Rescue Robots

C++ disaster-response simulator for FAST-NUCES Islamabad, Data Structures Lab,
Fall 2026. Final submission deadline in the supplied brief: **26 November 2026**.

## Current status

**Phase 2 starter only.** Entity records, module interfaces, memory-cleanup
scaffolding, CLI wiring and build configuration are present. Parsing, the graph,
queues, Dijkstra, scheduling, simulation and reporting are still TODO.
Unimplemented operations throw clear errors; no simulation results are claimed.
The submitted Phase 1 archive contained a DOCX report and six scenarios, no C++.
The brief requested initial C++ in Phase 1; this starter does not retroactively
complete that submission. Instructor feedback should guide any design revisions.

## Team

| Member | Roll number |
| --- | --- |
| Muhammad Usman | 25i-2583 |
| Hammad Muddassir | 25i-2617 |
| Muhammad Hussnain | 25i-2156 |

Responsibilities will be agreed after the team understands the system.

## Build and run

Use C++17. No third-party runtime libraries and no STL containers are used.
Standard streams, character utilities and exceptions support I/O and diagnostics.
Core data structures must be implemented by the team.

From the repository root with CMake and a C++ compiler installed:

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Linux / a single-configuration build:

```sh
./build/rescue_sim --help
./build/rescue_sim --run data/scenario_provided.txt
```

Windows / Visual Studio multi-configuration build (PowerShell):

```powershell
.\build\Debug\rescue_sim.exe --help
.\build\Debug\rescue_sim.exe --run data/scenario_provided.txt
```

You can also use Visual Studio's **Open a local folder** for the repository with
the C++ and CMake components installed. The compiler needs all `.cpp` files,
not just `main.cpp`. Set the working directory to the repository root or pass an
absolute scenario path. With g++ directly:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic src/*.cpp -o rescue_sim
./rescue_sim --help
```

At this stage `--help` succeeds; `--run` deliberately exits 1 with
`Not implemented: scenario parsing and validation`. Invalid CLI usage exits 2.
The CMake test only checks the starter's help, not simulator correctness.

## Read next

- [File-by-file guide](docs/FILE_GUIDE.md)
- [Design rules and open decisions](docs/DESIGN.md)
- [Implementation milestones](docs/IMPLEMENTATION_PLAN.md)
- [Input format](docs/INPUT_FORMAT.md)
- [Testing checklist](tests/README.md)
- [Actual starter checks and their limits](docs/STARTER_VERIFICATION.md)
- [Final report outline](docs/REPORT_OUTLINE.md)
- [Original brief](docs/reference/project-requirements.pdf)
- [Submitted Phase 1 report](docs/reference/phase1-submitted.docx)

## Scenario suite

All six inputs are preserved from the submitted ZIP. The supplied scenario also
matches the separately attached scenario_provided.txt byte for byte.

| File under data/ | Locations | Roads | Robots | Requests | Events | Ticks |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| scenario_01_priority_ties.txt | 5 | 5 | 3 | 4 | 0 | 30 |
| scenario_02_isolation_reroute.txt | 6 | 7 | 1 | 2 | 3 | 35 |
| scenario_03_battery_station.txt | 5 | 7 | 2 | 2 | 2 | 35 |
| scenario_04_priority_offline.txt | 4 | 5 | 2 | 3 | 5 | 30 |
| scenario_provided.txt | 56 | 117 | 12 | 60 | 20 | 250 |
| scenario_05_stress.txt | 112 | 234 | 24 | 120 | 40 | 500 |

## Planned output

Implement a chronological CSV log of ticks, entity IDs, state changes,
assignments, movement, energy, failures/releases and dynamic events, plus a final
summary of outcomes, response times, utilization, cost, resources, conflicts and
reassignments. Exact output schema and CLI controls for stepping/state inspection
must be finalized during implementation. See output/README.md.

## Collaboration

Create short feature branches, compile before pushing, and review one integrated
change at a time. Agree shared headers before splitting modules. Each teammate
must understand the complete implementation for the demo; ownership is not an
excuse to skip other modules. Do not add teammates or change repository visibility
without the repository owner's instruction.
