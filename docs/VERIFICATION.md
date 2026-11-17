# Verification on 17 November 2026

## Passed

- GCC 14.2, C++17, -O2 -Wall -Wextra -Wpedantic -Werror: compile/link clean.
- C++ unit/integration executable: **9,506 assertions passed**.
- All **20 scenarios** (six original plus 14 focused fixtures) executed twice.
- Independent Python replay confirmed every successful assignment's priority,
  FIFO order, capability, shortest-route cost, robot-ID tie and energy reserve.
- Replayed movement/charging/work confirmed resource accounting, no blocked-road
  entry, no offline actions, no double actions/completions, final states and metrics.
- Repeated event logs matched byte for byte; summaries matched except runtime.
- **25 malformed inputs** rejected with line-numbered diagnostics; missing input and
  bad CLI rejected; interactive step/run matched automatic logs; early quit reported
  partial ticks honestly.
- AddressSanitizer + UndefinedBehaviorSanitizer passed the same C++ and regression
  suites with ASAN_OPTIONS=detect_leaks=0 and UBSAN_OPTIONS=halt_on_error=1.
- Explicit tick counting fixed fractional-speed round-off; decimal/tiny-edge tests
  cover both extra-tick and premature-arrival regressions.
- The supplied case completed 60/60; stress completed 120/120. Measured outputs and
  five-run performance data are committed under output/.

## Limits of these checks

LeakSanitizer could not run because the execution environment uses ptrace; its
initial attempt returned the documented fatal ptrace limitation. Leak detection is
therefore **not claimed**. Ownership/repeated-load checks and ASan address checks
passed, but are not a substitute for running leak detection on an unrestricted host.

CMake and Windows/MSVC were unavailable. Direct g++ builds were verified. The
CMake configuration and Windows commands must still be checked on team machines.
No instructor feedback was provided, and no claim is made that every possible
valid scenario is solvable or that greedy scheduling is globally optimal.

## Reproduction

```sh
python tests/run_tests.py
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 python tests/run_tests.py --sanitize
python scripts/benchmark.py ./build/rescue_sim
```

On a normal host, first run sanitizers with leak detection enabled. Disabling it
above only reproduces this environment's address/undefined-behavior checks.
