# AI Rescue Robots: simplified code guide

23 November 2026 • Updated source version • All 27 files in src/

The project reads a city map and rescue requests from a text file. It chooses robots, finds routes, moves robots, performs rescue work and handles events one tick at a time. It then saves an event log, a final state file and statistics.

## What changed

Every enum was replaced with an ordinary int and named constants such as ROBOT_AVAILABLE and REQUEST_PENDING. Project namespace blocks and using namespace declarations were removed. The loader now uses simple text comparisons to read categories. Name-conversion functions have separate names, such as robotStateName() and requestStateName(). No comments or decorative menus were added to the C++ files.

Classes, structs, the custom Array template, pointers and error handling remain because they support the existing data structures. This is a focused simplification, not a claim that every unfamiliar C++ feature has disappeared.

## Reading by member

- Muhammad Usman (25i-2583): array, environment, scenario, scenario_loader and pathfinder. Also understand route checking inside Simulation and route installation inside Dispatcher.
- Hammad Muddassir (25i-2617): robot, rescue_request, event, pending_queue and dispatcher. Also understand events, release and work completion inside Simulation.
- Muhammad Hussnain (25i-2156): main, simulation, event_logger, statistics and build/run steps.
- All three: types.h and types.cpp, plus the full journey of one request.

This is a preparation division. simulation.cpp is shared integration work, so the file count alone does not measure each person's workload.

## How the files connect

main.cpp asks ScenarioLoader to fill a Scenario. Scenario holds the map, robots, requests and events. Simulation updates those records. Dispatcher uses PendingQueue and Pathfinder to assign work. EventLogger records actions, and Statistics calculates results from the updated records.

A .h file normally declares records and functions. Its .cpp file implements their behavior. Include headers and compile all src/*.cpp files together. array.h and event.h have no matching .cpp because their definitions are already in the headers.

---
# Shared files and the array

## types.h — shared constants and settings

This is the actual filename, not type.h. It defines meaningful names for integer values used across the program. For example, ROBOT_AVAILABLE is 0 and ROBOT_TRAVELLING is 1. A robot's state is now an int. Locations, capabilities, request categories, request states and event kinds follow the same pattern.

```cpp
int state = ROBOT_AVAILABLE;
if (state == ROBOT_AVAILABLE) {
    state = ROBOT_TRAVELLING;
}
```

It also defines NO_INDEX (-1, meaning no matching record), TEXT_CAPACITY (128 characters), INF (an unreachable-distance marker), EPS (a small floating-point tolerance) and Parameters (tick limit, speed, energy costs and charging rate). It declares the readable-name functions used by output code.

Keep the named constants rather than writing unexplained numbers. Different groups may reuse a number: robot state 0 and request state 0 mean different things. Because these fields are now integers, the compiler cannot stop you from mixing groups; use the correctly prefixed names.

## types.cpp — converts numbers into readable words

This is the actual filename, not type.cpp. It implements locationTypeName(), capabilityName(), categoryName(), robotStateName(), requestStateName() and eventTypeName(). Each uses a switch to return the corresponding text, or INVALID for an unknown value. For example, robotStateName(ROBOT_AVAILABLE) returns "AVAILABLE". Logs and state output call these functions.

Separate function names are needed because all their inputs are now int. They could no longer be distinguished by different enum parameter types.

## array.h — Usman's custom dynamic array

Array<T> owns a dynamically allocated array. T is a placeholder for the element type: Array<int> stores integers; Array<Robot> stores robots. reset(count) creates a fresh array of that exact size. operator[] allows array[index]; size() returns its length; swap() exchanges ownership. Its destructor releases memory with delete[].

The template stays in this header so it can work for each element type. = delete prevents accidental copying of owning arrays. Otherwise two arrays could try to delete the same memory. Scenario, Environment, Robot and Pathfinder use this storage. It is not an STL vector and does not grow automatically.

## Why std:: and ClassName:: still appear

std::cout means the C++ standard library's cout. Simulation::step means the step function belonging to the Simulation class. Neither requires you to write a namespace block. Project namespace declarations have been removed; these ordinary name qualifiers remain.

---
# Usman: scenario input

## scenario.h — stores one complete scenario

Scenario groups the scenario name, Parameters, Environment, robots, requests and events in one object. arrivalOrder and eventOrder store indexes telling Simulation which records become due first. It declares lookup, sorting and swap operations.

The program passes this same scenario to the simulation and statistics code. A reference such as Scenario& means the function uses that existing object rather than creating a separate copy.

## scenario.cpp — looks up IDs and orders records

findRobotIndex() and findRequestIndex() search for a record with a given external ID and return its array index. sortDueRecords() orders the index arrays by time while preserving file order for ties. swap() transfers the loaded contents between scenario objects.

External IDs are labels from the input file; array indexes are positions starting at zero. Robot ID 42 is not necessarily stored at robots[42]. The loader resolves IDs once so later code can directly access array positions.

## scenario_loader.h — declares the loading function

ScenarioLoader exposes load(path, target). main.cpp calls it with the selected text filename and an empty Scenario. Keeping this declaration in a header lets main use the loader without containing its implementation.

## scenario_loader.cpp — reads and validates the text file

Reader reads one line at a time, splits it into fields and checks the field count. integer() and number() reject malformed values or out-of-range numbers. Section checks enforce the required input order: SCENARIO, five PARAM records, LOCATIONS, CONNECTIONS, ROBOTS, REQUESTS, EVENTS and END.

readLocationType(), readCapability(), readCategory() and readEventType() compare input words with known labels. For example, "MEDICAL" becomes CAPABILITY_MEDICAL when reading a robot. These are ordinary if statements returning integer constants.

load() fills a temporary Scenario, rejects duplicate IDs and missing references, builds the adjacency lists, sorts due records and swaps the completed scenario into the target. A bad file produces an error with its line number. Loading into a temporary object avoids leaving the target half-filled after an error.

## File connection to explain

main.cpp selects the path. scenario_loader.cpp reads the data. scenario.cpp resolves and orders it. environment.cpp builds the map links. Only after a successful load does main create Simulation. Text input is the source of the map and tasks; they are not hard-coded into the algorithms.

---
# Usman: map and shortest paths

## environment.h — describes the graph

Location stores a place's ID, name, type and charging-station availability. Connection stores a road's ID, endpoints, positive cost and open/blocked status. NeighborNode stores a neighbor index, a road index and a pointer to the next neighbor.

Environment owns the location and road arrays and the linked adjacency lists. revision is a change counter used to detect when routes or charger distances may need recalculation.

## environment.cpp — builds and manages the map

buildAdjacency() creates neighbor links for both directions of each undirected road. The two links refer to the same Connection, so blocking that road affects both directions. Lookup functions convert location/road IDs to indexes. print() writes the map state; cleanup releases linked nodes.

Pathfinder follows these neighbor lists. Simulation changes road/station status when events occur and increments revision when the routing environment changes.

## pathfinder.h — declares route storage and operations

RouteMap contains distance, predecessorLocation, predecessorConnection and charger arrays. A predecessor remembers the earlier step in a shortest route. The header declares shortestPaths(), chargerPaths() and reconstruct(), plus the internal solve() operation.

## pathfinder.cpp — runs Dijkstra and builds routes

shortestPaths() gives the source distance zero and the other locations INF. solve() repeatedly selects the unvisited location with the smallest known distance, then checks its open roads. If going through that location is cheaper, it updates the neighbor's distance and predecessor. This array-based Dijkstra costs O(V² + E), where V is locations and E is roads.

chargerPaths() starts all operating charging stations at distance zero. It finds each location's nearest reachable charger and cost. This works for the project's undirected graph. reconstruct() follows predecessors from target to source, then reverses the saved road indexes to produce the travel order.

## File connection to explain

Dispatcher requests shortest paths from available robots and uses distances to choose one. Dispatcher::installRoute() copies the selected road sequence into that robot. Simulation follows the sequence and asks for a new one after relevant map changes. The charger distances are also used to reserve enough energy to reach a charger after rescue work.

Dijkstra is appropriate because the loader accepts only positive road costs. The implementation uses the project's arrays and linked lists, not an STL priority queue.

---
# Hammad: robot, request and event records

## robot.h — stores a robot's current condition

Robot stores its ID, location index, capability, integer state, maximum battery and current battery. It also stores the assigned request, route, current road and remaining road progress. Counters record travel, work, charging and energy use.

The route contains road indexes. routePosition says which road comes next. Keeping partial-road progress means the robot can take several ticks to cross one road. The record holds data; Simulation performs movement and work.

## robot.cpp — checks whether a robot can do a task

canServe(capability, category) returns true for a GENERAL robot or a matching specialist: medical for medical, fire for fire, supply for supply, search for search. Dispatcher calls this before considering distance or battery. Simulation also checks it when validating assignments.

## rescue_request.h — stores one rescue task

RescueRequest stores ID, report time, location, category, urgency and work duration. state records its current stage. assignedRobotIndex identifies its current owner. workStepsRemaining tracks unfinished work. Arrival/completion times and assignment/release/conflict counters support the final statistics.

A request begins as REQUEST_FUTURE, becomes REQUEST_PENDING when reported, then REQUEST_ASSIGNED, REQUEST_IN_PROGRESS and eventually REQUEST_COMPLETED if all work finishes. REQUEST_FAILED exists as a terminal value, but reaching the simulation's time limit does not automatically mark unfinished requests failed.

## rescue_request.cpp — checks whether a task is finished

isTerminal(state) returns true for REQUEST_COMPLETED or REQUEST_FAILED. Simulation uses it when applying urgency changes so completed or failed requests are not treated as active tasks.

## event.h — describes a scheduled change

Event stores a time, integer event type, resolved target index, optional urgency value and file order. Supported events block/unblock a road, disable/enable a station, change urgency and take a robot offline/online.

There is no event.cpp: this file only defines the record. scenario_loader.cpp validates each event and resolves its target. scenario.cpp orders the event indexes. Simulation::applyEvent() performs the action when its time arrives.

## File connection to explain

A robot and request refer to each other using indexes while assigned. When a robot goes offline, Simulation releases its task back to the pending queue while keeping completed work. The Event record describes the change; Simulation implements its consequences.

---
# Hammad: waiting queues and assignment

## pending_queue.h — declares the linked FIFO queue

PendingNode stores one request index and a next pointer. PendingQueue keeps head and tail pointers and declares enqueue(), remove(), contains() and front(). Simulation owns five queues, one for each urgency level.

## pending_queue.cpp — inserts, removes and cleans up

enqueue() attaches a new node to the tail in O(1) time. front() returns the head. remove() scans for a request, reconnects the surrounding links, updates head/tail if needed and deletes the removed node. contains() scans for membership. The destructor releases all remaining nodes. Searches and arbitrary removal are O(n).

FIFO means earlier entries are considered first within a priority level. A newly released task rejoins a queue at its tail. A pending task whose urgency changes moves to the tail of its new urgency queue.

## dispatcher.h — declares assignment and route installation

assign() receives the Scenario, five queues, current tick, charger-distance map and logger. installRoute() installs a chosen route in a robot. The dispatcher chooses assignments; Simulation performs the resulting actions over time.

## dispatcher.cpp — selects a feasible robot

assign() calculates routes from available robots, then scans urgency 5 down to 1. Within each queue it checks requests in FIFO order. For each request it considers only available, capable robots that can reach the target and afford travel, remaining work and travel onward to an operating charger.

```text
needed energy = (travel cost + charger cost) * energy per cost
                + remaining work steps * energy per work step
```

Among eligible robots it chooses the lowest travel cost, then the lowest external robot ID for a tie. It removes the request from its queue, links request and robot, changes their states and records the assignment. If no robot is feasible, that request stays pending and the scan continues; one impossible task does not stop all later tasks.

installRoute() calls Pathfinder::reconstruct(), then resets routePosition and records the target and current map revision.

## File connection to explain

Queues provide request order. robot.cpp checks capability. Pathfinder supplies distances and a route. Dispatcher makes the choice. Simulation starts the newly assigned robot's actions on the following tick. EventLogger records why the choice was made.

---
# Shared: the simulation engine

## simulation.h — declares the controller

Simulation stores a reference to the Scenario, a tick counter, arrival/event cursors, five pending queues, Dispatcher, EventLogger and cached charger routes. It exposes step(), run(), printState(), ticks(), finished() and log functions. Its private functions divide the work into smaller operations.

## simulation.cpp — advances everything in time

step() first checks whether the time limit has been reached. For the current tick it applies scheduled events, admits newly reported requests, refreshes charger distances when needed, advances existing robots, dispatches pending work, plans charging for idle robots, checks consistency and records the end of the tick. It then increments the counter. run() repeats step() until the horizon ends.

## Functions to understand inside this file

- applyEvent(): changes road/station status, urgency or robot availability. A robot-offline event can release its assignment.
- advance(): performs the robot's action for this tick according to its state. Offline robots do nothing. Work consumes battery and reduces remaining work; completion clears ownership.
- move(): enters an open road or continues a partial crossing, spends travel energy and updates progress. It can finish at most one road per tick.
- arrive(): detects arrival at a task or charger and changes state. Work or charging begins on a later tick, not in the same movement tick.
- prepareTaskRoute(): checks whether the map changed, replans at a vertex when needed and verifies the remaining task plus charger reserve is affordable.
- sendToCharger(): selects an operating reachable charger, starts charging if already there, or waits safely if none is affordable.
- release(): returns a task to a pending queue, preserves completed work and removes the current robot/request ownership links.
- changeState() and consume(): record state changes and update battery while checking its limits.
- checkInvariants(): catches inconsistent queue membership, ownership, battery or action counts. printState() displays current records.

## Member handoff

Usman should explain route recalculation and energy-distance inputs. Hammad should explain event effects, request release and completion. Hussnain should explain tick order, the run loop and output. A robot already crossing a road finishes that crossing even if the road closes; it cannot enter a blocked road afterward.

---
# Hussnain: entry point and results

## main.cpp — starts the program

main() reads command-line arguments and accepts --validate, --run or --interactive. It loads a Scenario, prepares output paths, creates Simulation and chooses the execution mode. Interactive mode accepts step, state, run and quit. At the end it saves results and prints a short summary. Errors are caught and displayed as a short message.

--validate checks input without running a simulation. --run executes all ticks. --interactive lets you inspect progress. Output directories are created automatically. An output path that would overwrite the input file is rejected.

## event_logger.h — declares event logging

EventLogger owns an output stream and declares open(), record() and flush(). record() accepts details such as tick, action, robot/request IDs, old/new states, cost, battery and reason. Other modules can record actions through this interface.

## event_logger.cpp — writes the action history

It opens the CSV, writes its column names and appends action rows. Text fields are escaped so commas or quotes do not break the file. Write failures raise an error. Simulation and Dispatcher call it during execution, giving a chronological explanation of what happened.

## statistics.h — declares summary operations

Statistics declares printSummary() for the console and writeSummary() for a CSV file. Both receive the final or current Scenario and executed tick count. writeSummary() also receives the measured execution time.

## statistics.cpp — calculates final numbers

collect() totals request states, response times, assignments, releases, conflicts and robot counters. printSummary() prints a few result lines. writeSummary() writes more metrics, including per-robot utilization and battery.

Response time is first arrival minus report time, for requests that have been reached. Utilization uses travel, work and charging ticks divided by online ticks. The runtime measures simulation execution; interactive waiting is excluded. Statistics reports stored state; it does not perform rescue work.

## File connection to explain

main.cpp controls the process. Simulation updates the data and EventLogger records the history as it happens. Statistics reads the resulting records at the end. The log explains the sequence; the summary explains the totals; the state file shows where every robot and request ended.

---
# Other project files

## Build, documentation and test files

- README.md: build commands, run commands, output descriptions and team details.
- CMakeLists.txt: optional build instructions for CMake. The direct compiler commands in this guide work without it.
- docs/SIMPLIFIED_GUIDE.md: the editable text of this updated file-by-file guide.
- docs/FILE_GUIDE.md: compact list of module responsibilities.
- docs/DESIGN.md: exact assignment, timing, energy and event policies.
- docs/INPUT_FORMAT.md: scenario sections, valid values and limits.
- docs/OUTPUT_FORMAT.md: event and summary field definitions.
- docs/VERIFICATION.md: tested cases, results and test limitations.
- docs/REVERSE_ENGINEERING.md: reading order and a worked execution trace.
- docs/REPORT.md and report.pdf: editable technical report and its rendered version.
- docs/STARTER_VERIFICATION.md: historical starter verification notes.
- docs/reference/: original instructor brief and submitted Phase 1 report.
- tests/test_core.cpp: C++ structure, routing and simulation tests, with its own main(). Do not add it to the simulator executable.
- tests/regression.py: independently replays event logs and checks selection, timing and results.
- tests/run_tests.py: compiles and runs tests through g++, without CMake.
- tests/fixtures/ and tests/invalid/: focused valid cases and intentionally malformed inputs.
- scripts/benchmark.py: measures repeated scenario runs.
- scripts/build_report.py: renders the technical report using Python/ReportLab; not required to run the simulator.

## Input and generated output

- data/scenario_provided.txt: supplied main case, with 60 requests.
- data/scenario_01_priority_ties.txt: priority and tie decisions.
- data/scenario_02_isolation_reroute.txt: isolation and route changes.
- data/scenario_03_battery_station.txt: battery and station changes.
- data/scenario_04_priority_offline.txt: urgency and robot availability changes.
- data/scenario_05_stress.txt: larger case, with 120 requests.
- output/*_events.csv: chronological actions. output/*_summary.csv: metrics. output/*_state.txt: final or partial snapshot. output/performance.csv: benchmark evidence.
- build/: locally generated executables/test output. It can be regenerated; it is not source code.

The previous report and recorded benchmark data remain historical evidence. This guide and the dated verification update describe the simplified source.

---
# Run on Windows without CMake

## Recommended: use your Visual Studio compiler

Use Visual Studio's C++ compiler and, if you prefer, VS Code as the editor. Visual Studio must have the Desktop development with C++ workload installed. VS Code by itself is not a compiler.

1. Download the updated GitHub project and extract it, or update your existing checkout.
2. Open Developer Command Prompt for Visual Studio from Windows Start.
3. Change to the folder containing src and data. Replace the example path below with your extracted folder.
4. Compile, then run only if compilation succeeded.

```bat
cd /d "C:\path\to\ai-rescue-robots"
cl /EHsc /std:c++17 src\*.cpp /Fe:rescue_sim.exe
rescue_sim.exe --run data\scenario_provided.txt
```

/EHsc enables C++ exception handling; /std:c++17 selects the required C++ version; /Fe names the executable. src\*.cpp compiles every implementation file and links them into that one executable. No CMake step is needed.

## Use the same commands inside VS Code

From the Developer Command Prompt, run code . to open this folder. In VS Code, open a new Command Prompt terminal and run the same cl and rescue_sim.exe commands. If code is not recognized, continue in the Developer Command Prompt; the project does not depend on the editor.

If an already-running VS Code window does not recognize cl, close it and reopen it from the Developer Command Prompt, or build in the Developer Command Prompt directly. Use the project folder as the working directory.

## Interactive demo

```bat
rescue_sim.exe --interactive data\scenario_01_priority_ties.txt
```

Enter step to advance one tick. Enter state to see the records. Enter run to finish the simulation. Enter quit to save and exit. An early quit saves a partial result. Repeating a run with the same output prefix replaces its previous output files.

Windows/MSVC commands are supplied for your machine; this update was compiled and tested with g++ on Linux. No Windows compiler was available here.

---
# Other direct commands and checks

## Windows PowerShell with g++ already configured

Open a terminal in the project folder. The explicit source list avoids relying on shell wildcard expansion.

```powershell
$sources = (Get-ChildItem src\*.cpp).FullName
g++ -std=c++17 $sources -o rescue_sim.exe
.\rescue_sim.exe --run data\scenario_provided.txt
```

## Linux or MSYS2 Bash with g++

```sh
g++ -std=c++17 src/*.cpp -o rescue_sim
./rescue_sim --run data/scenario_provided.txt
```

## What success looks like

The supplied case reports 60 completed, 0 failed and 0 remaining after 250 ticks. The stress case reports 120 completed after 500 ticks. These are results for those inputs, not a guarantee for every possible scenario.

Default files are output/run_events.csv, output/run_summary.csv and output/run_state.txt. Add --output output/demo to save under a different prefix. --validate checks a scenario before execution.

## Common errors

- cl or g++ not recognized: the selected compiler is missing or its environment is not loaded. For cl, use the Visual Studio Developer Command Prompt.
- Cannot open scenario file: check your working directory and input path. The current folder should contain data/.
- Undefined references/unresolved external symbols: compile all src/*.cpp, not just main.cpp.
- Multiple main definitions: exclude tests/test_core.cpp from the simulator build.
- Filesystem/C++ language errors: use a compiler supporting C++17 and the shown standard flag.

## Verification of this update

The strict g++ build passed with warnings treated as errors. Tests passed 9,506 C++ assertions, 20 scenario checks and 25 malformed-input checks, plus command-line and interactive tests. Event logs, final states and summary values matched the original executable across all 20 valid scenarios, excluding measured runtime. The direct non-CMake command was also tested.

To repeat the optional tests with Python and g++ installed, run python tests/run_tests.py. Python is not required for normal simulation runs. Study this guide beside the source, then follow one request through input, queue, assignment, travel, work and final output.
