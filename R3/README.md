# R3 · Frozen router with isolated board runs

[Overview](../README.md) · [Scoring and selection](../METHODS.md) · [Board results](../BOARDS.md)

R3 measured how one precompiled router performed without feedback from a model or operator during routing. GPT-6.3 Astra at high reasoning effort developed the program using the same board set. Blinding applied to the execution and scoring process. These projects were already familiar during development.

## Method

- Freeze code, parameters, queue and protocol with SHA-256 before launching the first board. Test the pipeline on synthetic data. Use Windows 11, an Intel Core i5-13500H, 16 GB RAM, Python 3.14, MSVC C++17 and KiCad 10.0.7. [Environment and original hashes](environment.json)
- Start a fresh Python worker per board in a directory identified by a hash. Give it the current input, rules and common code. The program could inspect geometry, layers, pad arrays and net names. It could not specialize by project ID, use previous board results, consult reference traces or request model help. Directory separation provided procedural isolation without an operating-system read barrier.
- Start the clock before input processing. Include rule extraction, input DRC, geometry, search, board writing, zone fill, rollback, validation and connectivity measurement. Exclude compilation, pre-staging, queue time, sealing, reference measurement and reporting. Apply the [common checkpoint rules](../METHODS.md#timed-selection-in-r3-and-r4).
- For each trial, allow up to four write/check passes, removing paths implicated in errors and dangling segments. Stop at full connectivity, at the time limit, after the schedule, or after at least six trials with some progress and four consecutive trials without a new minimum remaining count. Keep rejected and failed attempts in the log.
- Seal each board's events and checkpoints, verify the frozen files, then measure archived human layouts after all boards have closed.

### Frozen search schedule

The program used this fixed order. A memory floor could coarsen the nominal grid. The metric grid used 0.16 or 0.10 mm according to trace width. The array grid used one tenth of the detected pitch, or 0.08 mm when no array was found. Fine mode targeted 0.075 mm traces subject to rule limits.

| Trial | Engine | Size mode | Grid (mm or policy) | Seed | Soft search limit (s) | Extra obstacles | Bottom fill option |
|---|---|---|---|---:|---:|---|---|
| t01 | fast | adaptive | base | 0 | 65 | yes | no |
| t02 | negotiate | adaptive | metric | 62 | 78 | yes | no |
| t03 | deep | adaptive | array | 42 | 100 | yes | no |
| t04 | extended | adaptive | 0.16 | 62 | 110 | yes | no |
| t05 | negotiate | default | 0.127 | 41 | 105 | yes | yes |
| t06 | deep | fine | 0.05 | 61 | 125 | yes | no |
| t07 | negotiate | adaptive | 0.0625 | 44 | 150 | no | yes |
| t08 | deep | adaptive | 0.125 | 73 | 160 | yes | no |
| t09 | negotiate | fine | 0.08 | 89 | 180 | yes | yes |
| t10 | extended | adaptive | base | 101 | 190 | yes | no |
| t11 | deep | fine | 0.075 | 113 | 190 | no | yes |
| t12 | negotiate | adaptive | 0.10 | 127 | 220 | yes | no |

## Results

| Minutes | Full | Clean | Remaining | CCR | NCR | Critical completion | Stopped by cutoff |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 5 | 9 | 3 | 2,351 | 93.58% | 85.77% | 88.34% | 13 |
| 15 | 10 | 3 | 2,108 | 94.25% | 87.70% | 90.46% | 26 |
| 30 | 10 | 3 | 2,031 | 94.46% | 87.86% | 90.46% | 29 |
| 60 | 10 | 3 | 1,941 | 94.70% | 88.58% | 90.33% | 30 |

The router closed another 167 connections after 15 minutes without finishing an additional board. Critical completion fell slightly because remaining connections take priority over critical nets in the ranking. K28 was the only fully connected board in K21–K30.

Of 199 attempts, 183 passed verification, 12 were rejected and four ended in exceptions. K10 had no accepted improvement. It retained the input's 573 remaining connections at every cutoff. Excluding K10 from both workflows increases R3's final CCR to 96.21% and leaves R4 at 99.61%.

[Attempts and timings](attempts.csv) · [Verified ranks](verified.csv) · [Board metrics](metrics.csv) · [Summary](summary.csv)

Search time includes grid generation and planning. The `run_wall_s` value is repeated across checkpoints and should be counted once per board.

## Experiment files

[Study](../articles/02/README.md) · [Offline report](report.html) · [Source notes](source/README.md) · [Net tables](nets/) · [Scored boards](boards/) · [Legacy migration](migrated.csv) · [K10 rechecks](repeat.csv)
