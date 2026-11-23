# Implemented file guide

Headers define shared records and interfaces; the matching cpp implements behavior.

| File/module under src/ | Role |
| --- | --- |
| main.cpp | Validates CLI, loads scenario, selects run/interactive/validate, saves results. |
| array.h | Student-owned exact-size dynamic array, cleanup and ownership swap. |
| types.h/.cpp | Named integer constants, settings, sentinel values and readable-name functions. |
| environment.h/.cpp | Locations/roads, linked neighbor lists, ID resolution, state display. |
| robot.h/.cpp | Robot state, battery, partial crossing, owned route, counters and capability check. |
| rescue_request.h/.cpp | Request lifecycle/progress/owner/timestamps/counters and terminal-state check. |
| event.h | Time, action, resolved target, urgency value and original order. |
| scenario.h/.cpp | Entity ownership, safe swap, ID lookup and stable time-index ordering. |
| scenario_loader.h/.cpp | Bounded tokenization, line-numbered validation, ID resolution and transactional load. |
| pending_queue.h/.cpp | Manual linked FIFO append, scan, removal and destruction. |
| pathfinder.h/.cpp | Array Dijkstra, multi-source charger distances, deterministic path reconstruction. |
| dispatcher.h/.cpp | Five-level priority scan, feasibility, candidate tie-breaking, one-to-one assignment. |
| simulation.h/.cpp | Events, arrivals, movement/work/charging, rerouting, release/recovery, invariant checks. |
| event_logger.h/.cpp | Escaped CSV event rows, chronological action/state evidence and checked writes. |
| statistics.h/.cpp | Final state counts, response/utilization/resource metrics and measured runtime. |

CMakeLists.txt builds a reusable core, CLI and C++ test executable. tests/test_core.cpp
checks structures, routing against an independent Floyd-Warshall oracle and exact
timing cases. tests/regression.py independently replays logs and recomputes eligible
assignments using heap-based routing. tests/run_tests.py builds/tests without CMake.
scripts/benchmark.py records repeated measurements; scripts/build_report.py renders
the editable report to PDF. Python tooling is not part of the C++ simulator.

The six original cases are in data/. Additional tests are in tests/fixtures/ and
intentionally invalid cases in tests/invalid/. output/ contains real logs, final
states, summaries and performance evidence. The original brief/report are preserved
in docs/reference/. README.md describes usage; DESIGN.md and INPUT_FORMAT.md define
contracts; OUTPUT_FORMAT.md explains logs; VERIFICATION.md records checks and limits;
REVERSE_ENGINEERING.md provides a reading order and exact trace; REPORT.md/report.pdf
form the final technical report. STARTER_VERIFICATION.md is historical evidence.
