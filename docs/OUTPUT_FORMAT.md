# Output schema

## Chronological CSV

Columns: tick,event,robot_id,request_id,location_id,road_id,before,after,value,battery,reason.
CSV text fields are quoted and embedded quotes doubled. IDs are external IDs; -1
means not applicable. Tick -1 contains initial robot snapshots. Ticks 0..max_steps-1
contain actions; HORIZON at max_steps closes a full run. TICK_END marks completed ticks.

| Events | Meaning of value |
| --- | --- |
| INITIAL_ROBOT | Maximum battery; battery column is initial battery |
| REQUEST_ARRIVAL | Current urgency |
| SET_URGENCY | Requested new urgency (terminal requests ignore it) |
| CONFLICT | Eligible candidate count at successful dispatch |
| ASSIGN, REROUTE, CHARGER_ROUTE | Planned route cost |
| ENTER_ROAD | Full road cost; traversal was open at entry |
| MOVE | Actual cost units progressed this tick |
| TASK_START, RELEASE | Work steps remaining |
| WORK | One completed work step |
| RECHARGE | Energy gained |
| ROBOT_STATE, COMPLETE, ARRIVE_VERTEX | State/location transition; value unused |
| WAIT_REQUEST, WAIT_CHARGER | Unresolved decision and reason; value unused |
| BLOCK/UNBLOCK, STATION_DOWN/UP, ROBOT_OFFLINE/ONLINE | Applied scheduled change; appropriate target ID populated |
| TICK_END, HORIZON | Tick marker; horizon value is executed tick count |

The battery field is the robot's current battery after the recorded action. A
ROBOT_STATE row uses before/after robot states; request lifecycle rows use request
states. Events and their immediate release/state effects share the same tick;
rows preserve execution order. The scheduled-event marker is written after its
immediate effects. The source scenario plus this log can reconstruct major actions.
The log intentionally contains no wall-clock timestamps.

## Summary CSV

metric,value pairs include entity counts, ticks_executed/max_steps, all six request
states, remaining, responded, average/max response ticks, utilization, movement_cost,
battery_consumed, energy_recharged, conflicts, assignments, releases, reassignments,
execution_seconds and per-robot online/action ticks, utilization and final battery.
Only execution_seconds is nondeterministic. All definitions are in DESIGN.md.

## State text

NEXT_TICK, complete location/road listing, robot states/positions/battery/ownership/
partial-edge progress, and every request's state/urgency/owner/work remaining.
An early interactive quit writes an honest partial state and summary; no HORIZON
record is emitted until the entire configured duration has run.
