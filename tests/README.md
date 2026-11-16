# Test plan (not yet implemented)

Current CMake smoke check only verifies CLI help. The parser and simulator are
unfinished. Add focused C++ tests as each behavior is built; do not count this
checklist or starter compile as evidence of a working simulation.

| Area | Required checks |
| --- | --- |
| Parser | Six unchanged inputs; duplicate/sparse/missing IDs, bad counts, unknown tokens, missing END, trailing records, invalid numeric/battery/time values, long tokens, unsorted time records and malformed references. |
| Graph/routing | Undirected shared road status, known shortest paths, disconnected vertices, equal-cost ties, road closure and reconstruction. |
| Queues | Empty/single/multiple nodes, head/middle/tail removal, urgency update, no duplicate nodes and no unreachable-head starvation. |
| Assignment | Specialist/GENERAL rules; urgency/FIFO and robot-ID ties; one owner; travel/work/charger reserve. |
| Timing | New assignment acts next tick, exact crossing/work durations, no double action on arrival, same-time event order, correct horizon. |
| Changes | All seven events; closure during an edge; charger outage; offline mid-edge and mid-work; online recovery without stale ownership. |
| Resources | Never negative or above capacity, partial-edge consumption, no recharge during outage, safe stranded behavior. |
| Evidence | Completion once, final totals match, response/utilization denominators, actual cost/energy totals, deterministic logs across two runs. |
| Memory/performance | Failed-load cleanup, repeated load/destruction, sanitizer checks when available, multiple input sizes and stress measurements. |

Focused scenarios: priority_ties; isolation_reroute; battery_station;
priority_offline. In the supplied case, location 7 starts isolated and road 11
opens at tick 60; request 9 must not be served through a blocked road beforehand.
Specific exact output oracles should be derived after the open timing policies
are settled. Keep wall-clock measurements separate when comparing event logs.
