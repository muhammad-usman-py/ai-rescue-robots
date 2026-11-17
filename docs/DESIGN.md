# Implemented simulation policies

This document resolves the starter's open decisions. The Phase 1 data structures
and tick order are retained; the details below are the implemented policy.

## Tick order and horizon

Ticks run from 0 through max_steps-1, including idle ticks. Scheduled events are
processed first, then request arrivals, then existing robot actions in robot file
order, then dispatch, then idle-robot charger planning, invariant checks and a
TICK_END row. Stable time-index arrays preserve original file order on time ties.
Unsorted input records are accepted. No look-ahead at future events is used.

New assignments first act on the next tick. Travelling robots can finish one road
per tick at most; unused speed is not carried into a second road. Arrival consumes
the movement action, so rescue/charging begins the following tick. A same-location
assignment uses its next tick to enter IN_PROGRESS, then starts work one tick later.
The full horizon is always executed. Unfinished work is remaining, not failed.

## Dispatch and queues

Pending work uses five manually linked FIFO queues, scanned from urgency 5 to 1.
Within each queue, insertion order is authoritative. Unreachable or infeasible
requests do not block requests behind them. Pending urgency changes remove a
request from its old queue and append it to the new one. A no-op urgency change
keeps its position. Releases append to the tail of the request's current level.
Future urgency changes apply before arrival; assigned requests retain their
assignment; completed requests ignore urgency updates.

Candidates must be AVAILABLE, capable, reachable and able to pay for travel,
remaining work and a route from the task to a currently operating charger.
GENERAL serves any category. Minimum route cost wins; equal cost uses the smallest
external robot ID, regardless of file order. Each robot/request has one owner.
A conflict is counted once per successful dispatch decision with multiple eligible
robots. A reassignment is every assignment after a request's first assignment.

## Routes and resources

Roads are undirected and positive-weighted. Two adjacency nodes reference the same
road record. Dijkstra uses exact-size distance, predecessor and visited arrays.
Minimum-distance vertex ties use smallest external location ID; equal-cost
predecessors use smallest road ID. Multi-source Dijkstra calculates the closest
operating charger and reserve distance for every vertex, with station ID ties.

A robot cannot newly enter a blocked road. A road already entered can be finished
after closure. Road and charger changes increment an environment revision. Task
routes and reserve energy are rechecked at vertices; changed revisions trigger
Dijkstra and a REROUTE record. If the route or reserve becomes infeasible, release
the task to pending without discarding completed work. Changes while mid-edge
are handled after finishing that crossing. An arrival may enter IN_PROGRESS before
a fresh next-tick reserve check, but no infeasible work action is performed.

A road of cost c at speed s takes ceil(c/s) ticks and consumes exactly c times the
movement rate, up to floating-point round-off. Explicit remaining tick counts avoid
extra ticks caused by repeated decimal subtraction; the final crossing tick uses
the remaining cost. Costs are doubles; a 1e-8 tolerance handles resource round-off.
Work consumes one work-rate unit per work tick. Battery never goes below zero or
above capacity; actual consumption and recharged energy are tracked separately.

After dispatch, each unassigned AVAILABLE robot below full battery heads to the
nearest affordable operating charger, or safely waits if none is reachable.
RECHARGING robots finish charging before becoming eligible for dispatch. Charger
outages stop charging but do not prevent traversal. Returning robots replan after
a revision change. A stranded robot waits and is reconsidered each tick. There
is no requirement that every input contain a charger; without one, tasks cannot
meet the reserve policy and remain unresolved.

## Offline and work progress

An offline event releases the task and freezes all actions. Preserve its partial
edge cost, destination and remaining crossing ticks. On coming online, finish that
crossing without reviving the old assignment. At a vertex, become AVAILABLE.
Completed work steps belong to the request and survive interruption/reassignment.
First arrival is retained for response-time measurement; completion occurs once.
Duplicate online/offline, block/unblock, or station events are idempotent.

## Ownership and safety

Array<T> owns a single new[] allocation and disables copying. Scenario owns the
entity arrays; Environment owns adjacency nodes; each Robot owns its route;
PendingQueue owns nodes containing request indexes only. RouteMap owns routing
workspaces. Destructors free all corresponding ownership. Loading is transactional:
parse into a temporary Scenario, then swap only after validation and graph creation.
Every tick checks queue membership, ownership, compatibility, battery bounds,
work lifecycle and the one-action-per-online-tick bound.

## Metrics

Response time is first task arrival minus report time, among requests ever reached.
Zero responded requests produces zero mean/max plus responded=0. Utilization is
(travel+work+charging ticks)/online ticks, both per robot and weighted across all
robot-ticks; zero denominators produce zero. Movement includes actual partial-edge
progress even at the horizon. Releases and reassignments are distinct counters.
Execution time uses steady_clock and includes the simulation loop, invariant checks
and logging, but excludes input loading and final summary/state output. Interactive
timing excludes time waiting for a command. Only execution_seconds varies between
identical runs; event logs and all other summary fields are deterministic.

## Limitations

Greedy dispatch is not globally optimal. There is no collision/road-capacity model,
request preemption for higher urgency, inventory or clinical outcome model, future
event prediction, or GUI. Temporarily or permanently infeasible requests remain
pending under the horizon policy. FAILED is represented/reported but is not used
for temporary disruptions. Additional strategies require documented design changes.
