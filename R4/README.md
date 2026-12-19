# R4 · One independent agent session per PCB

[Overview](../README.md) · [Scoring and selection](../METHODS.md) · [Board results](../BOARDS.md)

R4 gave each board a fresh GPT-6.3 Astra session and a one-hour budget to design a routing algorithm, run it and improve submissions using KiCad feedback. The prespecified primary outcomes were full connectivity and full connectivity with zero reported DRC errors, both overall and on K21–K30.

## Method

1. Match input PCB hashes and effective settings to R3. Launch one ephemeral Codex CLI 0.177.1 session per board with high reasoning effort, the same [initial instructions](PROMPT.md) and no previous conversation. Use the same seeded order and concurrency limit as R3. The agent received no preinstalled routing code or R3 scores.
2. Provide a board-specific workspace with input, submission and feedback directories. Allow local Python, C++, KiCad and standard tools. Prohibit access to other cases, reference boards, network resources, external routers, other models and subagents. Disable search, memories, apps and plugins. Workspace write restrictions did not provide complete read isolation.
3. Start timing before launching the session. Include model service latency, reasoning, coding, routing and external verification. Permit early exit and finish checking queued submissions within the remaining budget. Exclude staging, queue time, freezing and reporting. No follow-up prompts or manual repairs were supplied.
4. Poll for new numbered PCB files about every 0.4 seconds. Accept files up to 220 MiB. Validate them serially per board in a separate copy with the original project name and matching rules. The evaluator only reads submitted boards. It runs KiCad DRC, saves refilled zones and measures the board independently with `pcbnew`. Each external command has a 300-second cap within the overall budget.
5. Feed results back only to that board's session. Score by verification time using the [common ranking](../METHODS.md#timed-selection-in-r3-and-r4). Preserve all boards in the primary analysis. The archived R3 and human results supply paired comparators.

## Results over time

| Minutes | Full | Clean | Remaining | CCR | NCR | Critical completion | Fewer / tied / more opens than R3 |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 5 | 4 | 4 | 3,998 | 89.09% | 71.99% | 58.84% | 7 / 3 / 20 |
| 15 | 20 | 6 | 619 | 98.31% | 94.97% | 91.99% | 16 / 10 / 4 |
| 30 | 27 | 8 | 141 | 99.62% | 99.08% | 99.96% | 20 / 10 / 0 |
| 60 | 29 | 8 | 139 | 99.62% | 99.10% | 99.96% | 20 / 10 / 0 |

At 60 minutes, R4 had 1,802 fewer open connections than R3. Pooled CCR rose by 4.92 percentage points and NCR by 10.52 points. K30 accounted for all 139 remaining connections, 94 unfinished target nets and the one unfinished critical net. K10 illustrates the distinction between the two endpoints. It had zero opens but 121 DRC errors, including 76 reports of shorting items.

Of 367 candidate records, 349 passed verification. Three boards were fully connected on their first verified improvement. Another 26 reached full connectivity later. This comparison depends on when an agent chose to submit and how much computing time remained. It cannot isolate the effect of further reasoning.

### Interrupted sessions

Four sessions stopped unexpectedly at 01:29:12 on 13 December 2026 (UTC+8) before a host restart. K06, K15, K22 and K23 had about 8.9, 23.4, 31.9 and 44.6 minutes of observations respectively. The recovery procedure used only verification events already on disk, applied the original ranking, and carried the best results forward. No session or candidate was rerun. Missing usage data stayed blank. The final eight queued boards started after the frozen hashes were checked again.

| Matched sample at 60 min | Boards | R4 full | R4 clean | R3 full | R3 clean | Human full | Human clean |
|---|---:|---:|---:|---:|---:|---:|---:|
| All | 30 | 29 | 8 | 10 | 3 | 24 | 5 |
| Excluding interruptions | 26 | 25 | 8 | 9 | 3 | 21 | 5 |
| K21–K30 | 10 | 9 | 2 | 1 | 0 | 7 | 0 |
| K21–K30 excluding interruptions | 8 | 7 | 2 | 1 | 0 | 5 | 0 |

K01–K10, K11–K20 and K21–K30 were prespecified by dataset order. Board number alone does not guarantee increasing difficulty. The complex group started with 22,886 open connections and finished with 139 in R4, for 99.39% CCR.

### Geometry on matched boards

Only boards fully connected by both methods enter each comparison. These subsets differ, so use each pair of rows together.

| Shared subset | Method | Vias | Track length (mm) | Bends | Critical-net vias |
|---|---|---:|---:|---:|---:|
| R4 and R3, 10 boards | R4 | 3,263 | 94,490 | 13,434 | 197 |
| | R3 | 5,299 | 97,474 | 29,683 | 409 |
| R4 and human, 24 boards | R4 | 15,972 | 291,368 | 62,873 | 2,900 |
| | Human | 20,272 | 343,804 | 171,373 | 2,735 |

A post hoc check matched 337 likely differential pairs across 12 of the 24 shared boards. It used positive/negative net-name suffixes and required completion on both layouts. The median absolute length mismatch was **0.456 mm for R4** and **0.025 mm for the reference**. R4 had a larger mismatch on 247 pairs. No electrical tolerance was specified. These measurements flag pairs for review without establishing timing, impedance or signal-integrity compliance.

## Data and audit scope

- [Board metrics](metrics.csv), [subgroup summaries](summary.csv) and [paired comparisons](paired.csv) include all four deadlines. `uninterrupted` excludes the four affected boards and `complex_valid` applies that exclusion to K21–K30.
- [Sessions](sessions.csv), [candidate verdicts](candidates.csv) and [verified ranks](verified.csv) document submissions and selection. Input tokens include cached tokens. Verification can overlap with agent work. Session duration and verification time should not be added together.
- [Selected board structure](structure.csv) covers 120 checkpoints and 93 distinct submissions. After normalizing line endings and trailing whitespace, all preserved the input body and added only segments, vias or zones. This check cannot assess a zone's electrical purpose.
- [Dimensions](dimensions.csv) gives rule minima and actual size distributions. [Matched pairs](matched_pairs.csv) lists absolute length differences in millimetres and combined via counts. [Environment](environment.json) records tool versions and original hashes.

## Experiment files

[Study](../articles/03/README.md) · [Offline report](report.html) · [Source notes](source/README.md) · [Net tables](nets/) · [Scored boards](boards/) · [Common prompt](PROMPT.md) · [Session code](source/boards/)
