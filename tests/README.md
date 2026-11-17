# Executable verification

Run `python tests/run_tests.py` from the repository root, or configure/build CMake
and run CTest. Python 3 is only required for the independent black-box suite.

- test_core.cpp: 9,506 assertions covering manual FIFO operations, 30 generated
  graphs checked against Floyd-Warshall, charger ties, exact interruption/timing
  expectations, partial-edge accounting, safe replacement and transactional errors.
- regression.py: runs all six original inputs and 14 focused fixtures twice;
  independently replays events, uses heap-based shortest paths to verify each
  assignment and queue priority, reconciles resources/states/metrics, checks
  deterministic logs, rejects 25 malformed cases, and tests interactive equivalence.
- fixtures/: valid focused scenarios. invalid/: deliberately bad input.

For AddressSanitizer/UBSan, `python tests/run_tests.py --sanitize` compiles both test
and CLI executables with sanitizers. On hosts running under ptrace, LeakSanitizer
may fail before reporting results; explicitly use ASAN_OPTIONS=detect_leaks=0
there and report that leak detection was not performed. Never hide sanitizer errors.

The source implementation is independent of Python and test-oracle data structures.
