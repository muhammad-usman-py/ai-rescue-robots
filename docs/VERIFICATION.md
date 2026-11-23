# Simplification verified on 23 November 2026

The project enums were replaced by named integer constants and int fields.
Custom and anonymous namespace blocks were removed from src/ and the C++ tests.
The loader uses explicit text comparisons; output helpers have distinct names.
No comments or decorative menus were added to the C++ files.

- Direct non-CMake `g++ -std=c++17 src/*.cpp -o rescue_sim` build passed.
- The final strict C++17 build passed with -Wall -Wextra -Wpedantic -Werror.
- 9,506 C++ assertions, all 20 regression scenarios and 25 malformed inputs passed.
- Missing-file, command-line, interactive-equivalence and partial-quit checks passed.
- Both old and new executables ran all 20 valid scenarios. Event logs and final
  states matched byte for byte; summary values matched except measured runtime.
- Supplied case: 60/60 completed in 250 ticks. Stress case: 120/120 in 500 ticks.
- No enum or namespace declarations remain in src/ or tests/test_core.cpp.
- Windows/MSVC and CMake were not tested here. The earlier sanitizer results below
  are historical checks; sanitizers were not rerun for this syntax-only update.

See SIMPLIFIED_GUIDE.md for each file and direct Windows/Linux build instructions.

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
