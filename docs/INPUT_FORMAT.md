# Input format and validation

Plain whitespace-separated text. Blank lines and lines whose first non-whitespace
character is # are ignored. No inline comment extension is introduced. Names are
single tokens. Sections appear in this order and have exactly their declared record
counts; comments do not count as records.

```text
SCENARIO name
PARAM max_steps value
PARAM speed value
PARAM battery_per_cost_unit value
PARAM battery_per_work_step value
PARAM recharge_per_step value
LOCATIONS count
id name type
CONNECTIONS count
id location_a location_b cost OPEN|BLOCKED
ROBOTS count
id start_location capability max_battery initial_battery
REQUESTS count
id report_time location category urgency duration_steps
EVENTS count
time action target_id [new_urgency]
END
```

The PARAM records can be in any order but each of the five must appear exactly once.
The lines under sections above are grammar descriptions; repeat them count times.

| Field | Accepted values |
| --- | --- |
| Location type | JUNCTION, BUILDING, HOSPITAL, DEPOT, CHARGING, COMMAND |
| Request category | MEDICAL, FIRE, SUPPLY, SEARCH |
| Robot capability | The four categories plus GENERAL |
| Event | BLOCK, UNBLOCK, STATION_DOWN, STATION_UP, SET_URGENCY, ROBOT_OFFLINE, ROBOT_ONLINE |
| Event target | Road for BLOCK/UNBLOCK; CHARGING location for station events; request for SET_URGENCY; robot for online/offline |
| Urgency | Integer 1 through 5 |
| Report/event time | Integer 0 through max_steps-1 |

IDs are positive 32-bit signed integers, unique within each entity type. Sparse IDs
are supported. All references must exist. Road endpoints are undirected; parallel
roads and self-loops are accepted. Road costs are positive. Input order need not be
time-sorted: stable auxiliary index arrays preserve file order on equal-time ties.

Explicit safety limits: 1-2,000 locations; 0-20,000 roads; 1-200 robots;
0-20,000 requests/events; 1-1,000,000 ticks and work-duration steps. Costs, speed
and all energy rates must be finite and between 1e-6 and 1e6; battery capacity is
between 1e-6 and 1e9; initial battery is between zero and capacity. Names have at
most 127 bytes. Physical lines have at most 4,095 bytes. These are documented
implementation limits, not instructor-imposed format changes. Increasing them
requires reviewing runtime and memory bounds.

Reject duplicate IDs/parameters, unknown keywords, missing sections, malformed or
nonfinite numbers, invalid references, bad counts, extra record fields, missing END,
and trailing noncomment content. Errors include line numbers. No simulation starts
from a partially loaded file. No change to the provided input file is required.
