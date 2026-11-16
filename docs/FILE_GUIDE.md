# What we will implement in each file

A `.h` file declares records and callable interfaces; its `.cpp` implements the
behavior. Headers shared by modules are the team's integration contract.

| File(s) | Responsibility to implement |
| --- | --- |
| src/main.cpp | CLI entry point; load a file, choose automatic or single-step mode, inspect states and report errors. Help and automatic-run wiring exist; interactive controls do not. |
| src/types.h | Shared enums, invalid-index sentinel and simulation parameters. Avoid conflicting state/type definitions across modules. |
| src/environment.h/.cpp | Location/road records; exact-size arrays; manual linked adjacency lists; shared undirected-road availability; ID lookups and safe ownership. |
| src/robot.h/.cpp | Robot capability checks, operational state, position/partial-edge progress, battery and assignment. Tick engine will coordinate state changes. |
| src/rescue_request.h/.cpp | Request lifecycle, one owner, remaining work, first response/completion times and completion-once rules. |
| src/event.h | Timed event record with resolved target index and original file order. Event application belongs in simulation.cpp. |
| src/scenario.h/.cpp | Own the environment and exact-size robot/request/event arrays. Helpers borrow them; copying ownership is disabled. |
| src/scenario_loader.h/.cpp | Read all sections, ignore comments, validate counts/values/IDs/references, resolve external IDs, build graph and prepare stable time indexes. |
| src/pending_queue.h/.cpp | Manual singly linked FIFO enqueue/removal/traversal; simulator owns five queues. Avoid duplicate queue membership. |
| src/pathfinder.h/.cpp | Array-based Dijkstra with positive weights, blocked-road filtering, deterministic ties and predecessor-based route reconstruction. |
| src/dispatcher.h/.cpp | Urgency/FIFO request order; feasible capability/state/route/energy checks; route-cost then robot-ID choice; one-to-one assignments and charger decisions. |
| src/simulation.h/.cpp | Tick order, due events/arrivals, travel/work/charging, rerouting, offline/online behavior, single-step/run modes, state inspection and horizon. |
| src/event_logger.h/.cpp | Structured chronological event output, stable ordering, explicit reasons and I/O failure handling. |
| src/statistics.h/.cpp | Accumulate action counters; calculate final outcomes, response times, utilization, movement, consumption and reassignments. |
| CMakeLists.txt | Compile/link all modules with warnings and run starter smoke check; extend tests as actual behavior is implemented. |
| data/*.txt | Six original external input cases; they are inputs, not C++ code or generated outputs. |
| tests/README.md | Future correctness, invalid-input, deterministic-output, memory and performance checks. |
| output/README.md | How to retain real simulation evidence later. |
| docs/DESIGN.md | Submitted rules, implementation details to settle, and invariants. |
| docs/INPUT_FORMAT.md | Compatible grammar and validation requirements. |
| docs/IMPLEMENTATION_PLAN.md | Dependency-ordered development tasks and acceptance criteria. |
| docs/REPORT_OUTLINE.md | Final report sections to fill with actual explanations and measurements. |
| docs/STARTER_VERIFICATION.md | Checks performed on the starter and what remains unverified. |
| docs/reference/* | Unmodified source brief and Phase 1 report for traceability. |
| .gitignore / .gitattributes | Keep build clutter out of Git and preserve scenario bytes. |
| README.md | Project status, build/run instructions, team and scenario overview. |

## How components fit together

main loads a Scenario through ScenarioLoader. Simulation owns the tick loop and
pending queues, asks Dispatcher to allocate work, and asks the routing module for
paths through Environment. Robots and requests share assignment indexes. Logger
records changes; Statistics derives final evidence from real recorded actions.

No module should silently invent a different priority, energy or timing policy.
When a shared header needs changing, coordinate with the other module owners.
