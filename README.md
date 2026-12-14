# KiCad autorouting benchmark · R2, R3 and R4

How much of a placed PCB can an agent route in one hour? On 30 KiCad projects, **R4 fully connected 29 boards**. **Eight** of those boards also had zero reported design rule check (DRC) errors. The other 21 still had errors under the enabled rules. All 139 remaining connections were on K30, the Amiga-4000 board.

This repository compares three ways of using GPT-6.3 Astra for routing. [R2](R2/README.md) allowed board-specific tuning, [R3](R3/README.md) ran a frozen program, and [R4](R4/README.md) gave a fresh agent session one board at a time. The archived human layouts provide an untimed reference.

## Final results

Each row covers the same 30 boards, with 36,646 initial connections and 10,423 target nets. **Full** means zero remaining connections. **Clean** requires both full connectivity and zero reported DRC errors. Completion rates pool counts across boards.

| Workflow | Full | Clean | Remaining | Connections (CCR) | Nets (NCR) | Critical nets |
|---|---:|---:|---:|---:|---:|---:|
| R2 · fixed dimensions | 7 | 4 | 3,670 | 89.99% | 73.67% | 70.75% |
| R2 · adaptive selection | 15 | 5 | 2,305 | 93.71% | 82.55% | 81.87% |
| R3 · frozen router, 60 min | 10 | 3 | 1,941 | 94.70% | 88.58% | 90.33% |
| R4 · independent agents, 60 min | **29** | **8** | **139** | **99.62%** | **99.10%** | **99.96%** |
| Archived human layouts | 24 | 5 | 730 | 98.01% | 96.45% | 99.05% |

[Compare all 30 boards](BOARDS.md) · [Read the measurement protocol](METHODS.md) · [Download the summary as CSV](summary.csv)

## What changed over time?

At five minutes the frozen program had fully connected more boards. By 15 minutes R4 had reached 20 boards, twice the R3 count. Between 30 and 60 minutes, R4 closed the last connection on **K20** and **K23**. That changed the board count from 27 to 29 while pooled CCR increased by only 0.0055 percentage points.

| Time limit | R3 full | R4 full | R3 clean | R4 clean | R3 remaining | R4 remaining |
|---|---:|---:|---:|---:|---:|---:|
| 5 min | 9 | 4 | 3 | 4 | 2,351 | 3,998 |
| 15 min | 10 | 20 | 3 | 6 | 2,108 | 619 |
| 30 min | 10 | 27 | 3 | 8 | 2,031 | 141 |
| 60 min | 10 | 29 | 3 | 8 | 1,941 | 139 |

R4 had fewer remaining connections than R3 on 20 boards at the final cutoff and tied on ten. On the prespecified complex group (K21–K30), R4 fully connected 9/10 and R3 connected 1/10. Two of those R4 boards also met the clean criterion.

## How to interpret the comparison

- **Four R4 sessions were interrupted.** K06, K15, K22 and K23 retained their verified submissions. Excluding those boards from both groups gives 25/26 full for R4 and 9/26 for R3. [Recovery and sensitivity analysis](R4/README.md#interrupted-sessions)
- **The clock covered different work.** R4 paid for model latency, algorithm development and verification within each hour. R3 started with compiled code. R2 used uneven tuning effort. The differences describe whole workflows on a dataset already used during development.
- **Connectivity alone cannot establish routing quality.** On the 24 boards fully connected by both R4 and the reference, R4 used fewer vias overall but more on name-matched critical nets. [Geometry and pair matching](R4/README.md#geometry-on-matched-boards)
- **The input matters.** Only eight inputs had zero reported DRC errors. All eight met the clean criterion in R4. Other boards could retain existing violations even when a candidate passed the checks. A clean result still requires electrical and manufacturing review.

## Verify the results

With Python 3.10 or later, run the following from the repository root. No packages or network access are required.

```sh
python verify.py
```

The [verification script](verify.py) recomputes the summary from board-level counts, replays both timed selections and checks the paired comparisons. See the [data guide](METHODS.md#data-guide) for column definitions and scope. The publication contains measurements and English descriptions of the experiments. Original PCB files, private session transcripts and local working directories are excluded. The published tables support an audit of the reported scores. Repeating the routing and KiCad checks requires the original projects and execution environment.
