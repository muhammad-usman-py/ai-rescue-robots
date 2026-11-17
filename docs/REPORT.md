# AI Rescue Robots
## Final technical report - Phase 2

Data Structures Lab, Fall 2026, FAST-NUCES Islamabad. Prepared 17 November 2026.
Team: Muhammad Usman (25i-2583), Hammad Muddassir (25i-2617), Muhammad Hussnain
(25i-2156). This implementation was developed with AI assistance and should be
reviewed and understood by every team member before the course demo.

## 1. Introduction, objectives and scope

The simulator coordinates autonomous rescue robots in an undirected weighted
road network after a disaster. Requests arrive over time, differ in urgency and
category, and require fixed-duration work. Robots have capabilities and limited
battery. Roads, chargers and robots can become unavailable during operation.
The goal is a coherent, reproducible simulation that respects constraints and
produces auditable evidence, rather than disconnected data-structure examples.

The implementation provides external input validation, map/robot/request inspection,
automatic and single-step execution, dynamic events, feasible dispatch, rerouting,
resource accounting, structured logs and final statistics. It uses C++17 and
student-implemented core structures, with no STL containers or external scheduling,
pathfinding, simulation or machine-learning libraries. Python scripts are separate
testing, benchmark and report-generation utilities.

The submitted Phase 1 report and six scenario files are preserved. That archive did
not contain an initial C++ implementation. This report describes the completed
Phase 2 code and actual executed results; it does not retroactively alter Phase 1.

## 2. Data structures and representation

Array<T> owns exact-size new[] allocations and disables copying. Record counts in
the input determine the sizes of location, road, robot, request and event arrays.
External IDs are resolved by linear scans during loading; runtime relationships
use stable array indexes. This supports sparse IDs without assuming ID equals index.

The environment uses an adjacency list: each undirected road has two linked neighbor
nodes pointing to one road record. Blocking that road updates a single shared flag.
Five manually implemented linked FIFO queues contain pending request indexes, one
queue per urgency. Appending is constant-time; arbitrary removal scans the list.

Shortest-path workspaces contain distance, visited and predecessor arrays. A robot
owns a route array of road indexes and retains partial-edge distance, destination
and ticks when interrupted. Auxiliary arrival/event index arrays are stably sorted
by time using insertion sort; entity records keep file order and stable indexes.

Scenario owns the entities; Environment owns adjacency nodes; PendingQueue owns its
nodes; Robot and RouteMap own their buffers. RAII destructors free those allocations.
Parsing uses a temporary Scenario and swaps into the destination only after complete
validation, graph creation and event ordering. Failed loads leave existing data intact.

## 3. Algorithms and coordination

Array-based Dijkstra selects the unvisited vertex with minimum distance and relaxes
open neighbors. All accepted road weights are positive. Equal-distance selection
uses location ID, while equal-cost predecessor choices use road ID. Reconstruction
follows predecessor edges and reverses the resulting path.

A multi-source variant starts every operating charger at distance zero. Because the
map is undirected, this supplies the minimum reserve distance from every task
location to a working charger. Ties select the smallest station ID. The charger map
is cached until an environmental revision changes.

Dispatch scans urgency 5 down to 1, preserving FIFO within each level and skipping
infeasible heads. Each available robot has one shortest-path map during a dispatch
pass. For a request, filter by availability, capability, reachability and battery:
travel energy + remaining work energy + charger reserve must fit current battery.
Minimum route cost wins; robot ID breaks equal-cost ties. Assignment removes the
queue entry and updates both sides of ownership atomically within the tick.

Greedy selection is deterministic but not a globally optimal scheduling algorithm.
There is no preemption of active work for later high-priority requests. GENERAL
robots can handle all categories; specialists only handle their own category.

## 4. Time, dynamic conditions and resources

A full run executes ticks 0 through max_steps-1. Each tick applies due events in
file order, admits requests, advances existing robot actions in robot file order,
dispatches pending work, plans charging for idle robots, checks invariants and logs
TICK_END. New assignments begin on the next tick. Stable time indexes handle input
records that are not globally sorted.

A road of cost c takes ceil(c/speed) ticks. Explicit crossing tick counts avoid
extra ticks from decimal subtraction; the final tick consumes remaining distance.
No unused speed is carried into another road. Arrival does not also perform work
or charging. Same-location assignments enter IN_PROGRESS next tick and work on the
following tick. Movement and work consume documented energy; recharging stops at
capacity. A small 1e-8 resource tolerance covers floating-point round-off.

Road closures prevent new entry but allow an existing crossing to finish. At a
vertex, changed revisions trigger rerouting and resource revalidation. Infeasible
assignments are released to pending. Station outages stop charging without blocking
travel. Idle robots below full charge seek the nearest affordable operating charger;
if none is reachable, they wait safely. Recharging robots become eligible only when
full. A valid scenario without chargers remains unresolved under the reserve rule.

Offline events release assignments, freeze actions and preserve crossing progress.
Online robots finish any retained crossing without reclaiming the released task.
Completed work steps are retained on the request. Urgency updates move pending
requests to the new queue tail, update future requests before admission, and do not
preempt active work or reopen completed requests. Repeated identical events are
idempotent. Unfinished requests at the horizon remain unresolved, not falsely failed.

## 5. Complexity and alternatives

Let V, E, R, Q, K and T denote locations, roads, robots, requests, events and ticks.

| Operation | Time | Extra space |
| --- | --- | --- |
| Build adjacency lists | O(V + E) | O(V + E) |
| Resolve one external ID | O(N) in the relevant entity array | O(1) |
| Stable time-index sorting | O(Q squared + K squared) worst case | O(Q + K) |
| FIFO append / arbitrary removal | O(1) / O(Q) | O(1) per node |
| One Dijkstra or charger-map computation | O(V squared + E) | O(V) |
| Dispatch pass | O(R(V squared + E) + RQ + Q) | O(RV) |
| Invariant checks per tick | O(R + Q) | O(Q) |
| Total resident model and route memory | - | O(V + E + R + Q + K + RV) |

Loading includes duplicate-ID scans and reference resolution, so its worst case is
quadratic in individual record counts plus reference-scan costs; it is not simply
linear allocation time. Active rerouting and charger planning can add O(R(V squared
+ E)) per tick. A conservative complete-run bound includes those costs plus dispatch,
queue removals, invariants and log-output size; not every robot replans every tick.

An adjacency matrix would consume O(V squared) memory instead of sparse lists.
Heap-based Dijkstra improves asymptotic routing but requires another manual data
structure; the array version remains fast at required sizes. A priority heap needs
extra indexing for arbitrary urgency updates; five FIFO queues match the five
urgency values directly. Balanced trees improve ID lookup but add rotations; simple
load-time scans are easier to audit at this scale. Floyd-Warshall's all-pairs table
would require updates after closures and larger preprocessing/storage.

## 6. Implementation and evidence formats

The entry point delegates to ScenarioLoader, Scenario and Simulation. Dispatcher
uses Pathfinder and PendingQueue; Robot/RescueRequest carry state; EventLogger and
Statistics expose evidence. Modules share declarations through headers. The complete
module map and reading order are in FILE_GUIDE.md and REVERSE_ENGINEERING.md.

Input rejects bad counts, duplicate IDs/parameters, invalid references/types,
nonfinite or out-of-range numbers, unknown events, missing END and trailing content.
Errors include line numbers. Documented bounds cap allocations and text size; the
provided scenario loads unchanged. Interactive state includes the complete map,
robot position/battery/edge progress and every request's state/owner/work remaining.

The event CSV includes tick, event, external IDs, before/after states, numeric value,
battery and reason. Assignments, entry/movement/arrival, work, completions, releases,
resource changes and all scheduled events are recorded. A summary CSV provides
counts, response times, utilization, costs, energy, conflicts and reassignments.
Wall-clock runtime is separated from deterministic event records. Partial quits
report ticks_executed distinctly from the full horizon.

Response time is first task arrival minus report time among requests reached.
Utilization includes travel, work and charging ticks divided by online ticks, as
specified in Phase 1. Movement includes partial-edge progress; consumed and recharged
energy are separate. A conflict counts a successful dispatch with multiple eligible
robots, and reassignment counts each assignment after a request's first.

## 7. Testing and measured results

GCC 14.2 compiled the complete sources with C++17, -O2 and strict warnings as errors.
The C++ suite passed 9,506 assertions. It checks queue operations; Dijkstra against
an independent Floyd-Warshall oracle on 30 generated graphs; charger ties; exact
movement/work timing; offline interruptions; transactional errors; and repeated loads.

An independent Python oracle replayed all six original cases and 14 additional
fixtures twice. It recomputed route feasibility and eligible dispatch choices with
heap-based shortest paths, verified priority/FIFO/robot-ID choices, checked road and
robot availability, reconciled resource/state metrics and compared logs byte for
byte. It also rejected 25 malformed input variants and tested interactive equivalence,
missing files, CLI errors and partial quit. All checks passed.

The supplied case completed 60 requests in its 250-tick horizon; stress completed
120 in 500 ticks. The four small original cases completed 4, 2, 2 and 3 respectively.
These outcomes are input-specific and do not imply universal solvability. In the
provided case, the isolated-location request was not served before the road opening.

Five-run medians below include the simulation loop, invariant checks and event-log
I/O; they exclude parsing and final summary/state writes. This is a shared virtualized
Linux host, so values are illustrative. Exact compiler/CPU metadata and min/max
ranges are in output/benchmark_environment.txt and output/performance.csv.

| Scenario | V | E | R | Q | T | Median ms |
| --- | --- | --- | --- | --- | --- | --- |
| 01_priority_ties | 5 | 5 | 3 | 4 | 30 | 0.132 |
| 02_isolation_reroute | 6 | 7 | 1 | 2 | 35 | 0.111 |
| 03_battery_station | 5 | 7 | 2 | 2 | 35 | 0.123 |
| 04_priority_offline | 4 | 5 | 2 | 3 | 30 | 0.132 |
| 05_stress | 112 | 234 | 24 | 120 | 500 | 59.068 |
| provided | 56 | 117 | 12 | 60 | 250 | 5.831 |

The stress input doubles the provided case's V/E/R/Q/T counts. Measured growth is
consistent with more repeated routing work, but six heterogeneous workloads do not
prove an asymptotic complexity law. A controlled scaling experiment would also hold
connectivity, arrivals and event distributions constant.

AddressSanitizer and UndefinedBehaviorSanitizer passed both suites with leak detection
disabled. LeakSanitizer itself cannot operate under this environment's ptrace setup;
therefore no leak-detection success is claimed. CMake and Windows/MSVC execution
were unavailable; direct GCC builds were tested. Those environment-specific checks
remain for team machines. Ownership checks and address sanitization do not replace
an unrestricted-host leak test.

## 8. Limitations and conclusion

This is a complete command-line implementation with reproducible supplied/stress
runs and inspectable data-structure choices. It intentionally omits collisions,
road capacity, globally optimal scheduling, future-event prediction, inventory and
clinical outcomes. Finite input limits are documented. FAILED is a supported state
but temporary disruptions follow the pending/remaining policy instead.

Before submission, the team should review the code and AI-use rules, incorporate any
instructor feedback, run the project on its own machines and prepare to explain all
modules. The reverse-engineering guide starts with a same-location rescue, then adds
travel, priority, resources and interruptions. No instructor approval is implied.
