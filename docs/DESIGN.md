# Design baseline and decisions

The submitted Phase 1 report is the baseline, not proof of implementation.
Instructor feedback has not been supplied. Record justified changes here before
coding dependent behavior.

## Submitted rules

- Weighted, undirected graph; two neighbor nodes reference one road record.
- Exact-size manual arrays from section counts; linear external-ID resolution
  while loading. Never assume IDs are consecutive.
- Five linked FIFO queues, urgency 5 down to 1. Queue-entry time then file order
  determines ties. A pending urgency change removes/re-enqueues at the new tail.
  An unreachable head must not prevent later eligible requests being considered.
- Candidate robots must be online, idle, capable and energy-feasible. Choose
  minimum route cost, then lowest robot ID. GENERAL handles every category.
- Array-based Dijkstra: O(V^2 + E) per search, O(V) workspace. Cache only while
  positions/graph state remain valid. Phase 1's dispatch estimate excludes extra
  charger-reserve searches; include those in the final complexity analysis.
- Tick order: events in file order; new requests in file order; existing travel,
  work and charging; dispatch; chronological recording. Record each action when
  it occurs and finish the tick with a snapshot if needed. New assignments first
  act on the following tick.
- A blocked road cannot be newly entered; an already-started crossing may finish.
  Reroute from a vertex; release unreachable assignments back to pending.
- Crossing cost c at speed s takes ceil(c/s) ticks and consumes c times movement
  energy rate in total. Work consumes duration times work energy rate.
- Assignment needs energy for the task route, work, and a valid route to an
  operating charger. Recheck when roads/stations change. Charging is capped at
  capacity; station downtime stops charging, not road traversal.
- Offline robots pause and release their request; keep position/partial-edge
  progress. Online recovery must not revive a stale request assignment.
- At the horizon, unfinished requests count as remaining, not silently failed.
- Response time: first arrival at request location minus report time. Utilization
  includes travel/work/charging ticks divided by online ticks (as Phase 1 defines).

## Implementation details still to agree

These are not silently settled by the starter:

1. Horizon convention: recommended ticks 0 through max_steps-1, no early stop
   while future events/requests exist. Document accepted time bounds accordingly.
2. Stable time-index arrays: inputs need not be globally time-sorted. Preserve
   record arrays in file order and stably order auxiliary indexes by time/file
   order before using cursors. Do not drop out-of-order records.
3. Equal-cost paths and equally near chargers: define explicit ID-based ties.
4. Partial-edge energy: recommended charge min(speed, remaining edge cost) times
   rate each tick, no leftover movement spilling into another edge that tick.
   Count actual progress, not whole-road cost when travel has not finished.
5. A robot arriving at a vertex must not also perform a full work or charging
   action that tick. Define same-location assignment start timing too.
6. After offline interruption, decide whether completed work steps are retained.
   Keep first-arrival time stable for response metrics, regardless of reassignment.
7. If station outages or closures invalidate the battery reserve mid-task, define
   safe wait/return/release behavior; never let energy fall below zero.
8. Clarify idempotent events (e.g. setting the same urgency), urgency updates
   before report time and during assignment, and exhausted/stranded robots.
9. Define active-work counters, conflict-count frequency, reassignment counts
   and zero-denominator metrics consistently. Keep runtime out of event logs.
10. Starter names use 128-byte character arrays. Bound reads and reject oversized
    names explicitly, or replace with a student-owned dynamic character buffer.

## Ownership and invariants

Scenario owns entity arrays; Environment owns its arrays and adjacency nodes;
PendingQueue owns queue nodes only. Future path buffers need an explicit owner
and destructor. Initialize pointer arrays before allocation can partially fail;
validate counts and allocation limits before allocating. Do not copy owning
classes. A failed parse must clean up safely and never start simulation.

One robot per request and one request per robot. Each pending request is in
exactly one queue. Completion happens once. Battery is within capacity, offline
robots never act, and every movement uses a valid road under the crossing rule.

## Alternatives retained for the report

Compare adjacency matrix versus lists, heap versus array Dijkstra, priority heap
versus five FIFO queues, and balanced trees versus linear load-time ID lookup.
Use measured stress evidence before introducing extra algorithmic complexity.
