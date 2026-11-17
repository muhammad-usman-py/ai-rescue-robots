# Real execution evidence

The scenario_*_events.csv, scenario_*_summary.csv and scenario_*_state.txt files
were produced by the completed C++ simulator on 17 November 2026. The six source
scenarios in data/ were not edited. The provided input completes 60 requests; the
stress input completes 120. Smaller cases complete 4, 2, 2 and 3 respectively.

performance.csv contains five-run median/min/max timings; benchmark_environment.txt
records compiler, host CPU and measurement scope. Wall-clock values naturally vary.

Regenerate one evidence set:

```sh
./build/rescue_sim --run data/scenario_provided.txt --output output/scenario_provided
```

Generated outputs are ignored for routine debugging; these reviewed artifacts are
intentionally versioned. Use `git add -f output/<filename>` when replacing evidence.
Do not compare execution_seconds for determinism; compare event logs byte for byte.
