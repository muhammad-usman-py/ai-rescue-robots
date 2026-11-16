# Scenario input contract

Implement the supplied file unchanged. Whitespace separates tokens; names have
no spaces. Ignore blank lines and lines beginning with `#` (allow leading
whitespace before a comment). Count records, not physical lines. No format
extensions are introduced by this starter.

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

Each section has exactly its declared number of records; placeholders above
describe grammar, not a complete runnable scenario.

- Locations: JUNCTION, BUILDING, HOSPITAL, DEPOT, CHARGING, COMMAND.
- Categories: MEDICAL, FIRE, SUPPLY, SEARCH. Robot capability additionally allows
  GENERAL, which can serve any request category.
- Events: BLOCK/UNBLOCK target a connection; STATION_DOWN/STATION_UP a CHARGING
  location; ROBOT_OFFLINE/ROBOT_ONLINE a robot; SET_URGENCY a request and urgency.
- Urgency ranges from 1 to 5; road costs and work durations are positive.
- All parameters must be present and positive under the submitted policy.
- IDs must be unique within their entity type, and references must exist.
- Battery: positive capacity and initial battery between zero and capacity.
- Reject malformed numbers, nonfinite values, duplicate sections/parameters,
  unknown tokens, extra fields, count mismatch, missing END, and trailing
  noncomment content. Include a useful line number and reason in each error.
- Validate event times against the agreed horizon; document request-time bounds.
- Retain file order for equal-time records. Do not require consecutive IDs or
  silently assume globally sorted times. Resolve raw IDs to indexes after parsing.
- Add deliberate limits for safe allocation and bounded text handling; reject
  excessive inputs clearly instead of allocating from unchecked counts.

The initial C++ loader is a stub. These rules are implementation requirements,
not a claim that validation already works.
