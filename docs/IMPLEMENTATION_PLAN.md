# Phase 2 implementation plan

Today establishes the structure only. Team ownership is intentionally unassigned.
First agree interfaces and the open policy decisions in DESIGN.md, then divide
work by the dependencies below.

1. **Load and inspect:** implement ID lookup, parser/validator, exact-size arrays
   and adjacency lists. Acceptance: load all six scenarios unchanged, inspect
   counts/entities, reject invalid inputs cleanly, and leak no memory on failure.
2. **Route and prioritize:** implement five FIFO queues, removal/re-enqueue,
   capability checks, Dijkstra and route reconstruction. Acceptance: known small
   graph distances, blocked paths, sparse IDs, deterministic ties and no duplicate
   queue membership.
3. **Coordinate:** implement robot selection, energy-to-work-and-charger checks,
   atomic assignments and safe releases. Acceptance: one-to-one assignment,
   correct priority/robot ties and no infeasible robot selected.
4. **Advance time:** implement due records, documented tick sequence, movement,
   work, recharge, all seven event types and rerouting/offline recovery. Acceptance:
   four focused scenarios show expected behavior with chronological logs.
5. **Expose and measure:** finish single-step/automatic controls, environment,
   robot and request-state inspection, structured logs and action-based metrics.
   Acceptance: same-input deterministic records and counts reconciling with state.
6. **Validate and submit:** run the provided and stress scenarios; test malformed
   inputs and memory safety; benchmark multiple sizes with hardware/build details;
   complete report, README, real supplied-scenario outputs and demo preparation.

Do not label a stage complete just because it compiles. Tests should verify
observable behavior independently of implementation. Keep integrated builds
working as teammates merge modules.

## Final deliverables checklist

- [ ] Complete compiling C++ with student-implemented core structures; no STL containers.
- [ ] All required input, inspection, step/run, dynamic-change and logging behavior.
- [ ] At least three increasing-difficulty scenarios plus full minimum/stress cases.
- [ ] Unchanged provided scenario loads and runs; its real log and summary included.
- [ ] Performance evidence for multiple sizes, including 112/234/24/120/500 stress.
- [ ] Complexity, alternatives, limitations and memory ownership explained.
- [ ] Final report and up-to-date README.
- [ ] Every teammate can explain the integrated program during the demo.
