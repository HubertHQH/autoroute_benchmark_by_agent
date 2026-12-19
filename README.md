# KiCad autorouting benchmark · R2, R3 and R4

How much of a placed PCB can an agent route in one hour? On 30 KiCad projects, **R4 fully connected 29 boards**. **Eight** of those boards also had zero reported design rule check (DRC) errors. The other 21 still had errors under the enabled rules. All 139 remaining connections were on K30, the Amiga-4000 board.

This repository compares three ways of using GPT-6.3 Astra for routing. [R2](R2/README.md) allowed board-specific tuning, [R3](R3/README.md) ran a frozen program, and [R4](R4/README.md) gave a fresh agent session one board at a time. The archived human layouts provide an untimed reference.

## Read the studies

| Round | Read on GitHub | Other formats |
|---|---|---|
| R2 | [What 19 micrometres tell us about PCB autorouting](articles/01/README.md) | [PDF](articles/01/article.pdf) · [HTML](articles/01/index.html) |
| R3 | [How reliably can an LLM-written router finish a board?](articles/02/README.md) | [PDF](articles/02/article.pdf) · [HTML](articles/02/index.html) |
| R4 | [How complex a PCB can an independent LLM agent route in an hour?](articles/03/README.md) | [PDF](articles/03/article.pdf) · [HTML](articles/03/index.html) |

## Explore the boards offline

[Download the repository ZIP](https://github.com/HubertHQH/autoroute_benchmark_by_agent/archive/refs/heads/main.zip) and extract the entire directory, or make a shallow clone. Allow about 2 GB for the extracted files, plus space for the download or Git history.

```sh
git clone --depth 1 https://github.com/HubertHQH/autoroute_benchmark_by_agent.git
```

Open [index.html](index.html) locally in a modern browser. The GitHub file view shows HTML source. Keep the folders together so the reports can open the comparison viewers. No web server, package installation or model access is required.

- Choose a board in the dashboard or open the [K20 viewer](viewer/K20/index.html?source=0&other=1&net=S0SDQ2). Compare two versions, zoom together, isolate a layer or search for a net.
- Open the [R2](R2/report.html), [R3](R3/report.html) or [R4](R4/report.html) report to follow individual attempts and inspect the recorded results.
- For precise measurements, open the KiCad files with their companion project settings. The viewers use simplified geometry. They omit filled copper and cannot replace refill, DRC or electrical review.

| Files | What is included |
|---|---|
| [K01–K30](inputs/README.md) | Thirty original unrouted boards, matching project files, upstream revisions, notices and license information |
| [R2 fixed](R2/fixed/) · [R2 adaptive](R2/adaptive/) | Two selections per board, with the effective rules |
| [R3 boards](R3/boards/) · [R4 boards](R4/boards/) | Final scored files, including the retained K10 input in R3 |
| [Board file index](files.csv) | Relative paths for all 150 PCB files |
| [R2 source](R2/source/) · [R3 source](R3/source/) · [R4 source](R4/source/) | Routing code, experiment scripts and historical dependencies documented by round |
| [Research data](articles/evidence/) | Selected paths, power and ground connections, timing-group lengths and pad geometry behind the figures |

The study text, charts and reports are in English. Original CAD data and upstream notices retain their source languages. Consult each project's [terms and attribution](inputs/README.md) before reuse. The same source designs underlie the routed derivatives.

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

The [verification script](verify.py) recomputes the summary from board-level counts, replays both timed selections and checks the paired comparisons. See the [data guide](METHODS.md#data-guide) for column definitions and scope.

The [file verifier](verify_files.py) checks SHA-256 manifests, compares input and timed output hashes with the score tables and checks net counts against the per-net exports. It reads the full checkout.

```sh
python verify_files.py
```

This archive includes the scored selections, process records, checkpoint metrics and viewer data. Intermediate PCB submissions and the original human PCB files are outside the download. The human comparisons use archived measurements and geometry. Private transcripts, machine caches and local build products are omitted. The routing code records the experiment and may require the original Windows and KiCad setup, paths and intermediate data to run. Read the source notes before executing it.
