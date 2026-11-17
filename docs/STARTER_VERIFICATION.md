> Historical record of the initial starter. See VERIFICATION.md for the completed implementation.

# Starter verification

Checked on 16 November 2026 in a Linux environment:

- All source modules compiled and linked with C++17 and
  `-Wall -Wextra -Wpedantic -Werror`.
- `--help` exited 0 and identified the program as a Phase 2 starter.
- `--run data/scenario_provided.txt` exited 1 and explicitly reported the
  unimplemented parser, as intended for this scaffold.
- Invalid CLI arguments exited 2 with an explanatory message.
- All six scenario files matched the submitted ZIP byte for byte; the provided
  scenario also matched the separately supplied attachment.
- A preparation-time script checked each scenario's declared section counts.
- No STL container headers occur in the starter source.

These checks do **not** validate parsing, routing, scheduling, simulation or
metrics: those implementations do not exist yet. CMake was unavailable in the
preparation environment, so the direct compiler build was used. Visual Studio
and CMake builds still need verification on the team's machines.
