# R2 · Fixed dimensions and adaptive selection

[Overview](../README.md) · [Scoring](../METHODS.md) · [Board results](../BOARDS.md)

R2 asked how many boards a custom router could connect when it had to preserve project dimensions, and how that changed when the search could also use smaller legal dimensions. It revisited 30 known boards after earlier work exposed difficulties loading legacy clearances and via settings.

## Method

1. Copy each unrouted board with its matching project and design rules. Use KiCad 10.0.7 and `pcbnew` to extract loaded settings, layout and pad geometry. For K12, migrate the legacy project's width, via, clearance and net-class fields, falling back to Default where assignments are absent. Use a conservative 0.5 mm edge clearance for K10 search.
2. Generate per-net profiles. **Fixed** preserves the configured track width, clearance, via diameter and drill. **Adaptive** also considers narrower traces and smaller vias while retaining clearance. The starting adaptive policy targets 0.16 mm on two-layer boards and 0.10 mm on multilayer boards, with a 0.20 mm drill target. It accounts for project minima and annular ring limits, and keeps smaller configured sizes when applicable.
3. Compare the first candidates using the same base search program and grid within each board. Then allow board-specific refinements such as negotiated congestion, rip-up and rerouting, different search grids, pad entry, via placement, ground pours and solder-mask obstacles. K28 received extra long-distance search. GPT-6.3 Astra wrote and ran the local Python and MSVC C++17 code. No third-party router or reference traces guided the search.
4. Refill zones, check candidate copies, and remove offending paths or dangling items before rechecking. The adaptive pool includes fixed candidates. Selection prioritized avoiding extra non-mask errors, then fewer opens, fewer added errors and default dimensions. Verify actual geometry for the fixed group. K16, K22 and K27 had adaptive candidates that also met the fixed dimensions. K12 and K20 received later mask-opening corrections.
5. Recheck the selected files and reference under matched project settings. Verify layout and pad fingerprints, dimensions, connectivity and error counts by category. Recorded elapsed time from staging through the last candidate was below 3,600 seconds per board. Final validation was accounted for separately. The timing records do not isolate model reasoning or manual adjustments.

## Results

| Policy | Full on first attempt | Full after tuning | Clean after tuning | Remaining | Completed nets | Critical nets completed |
|---|---:|---:|---:|---:|---:|---:|
| Fixed | 2 | 7 | 4 | 3,670 | 7,679 / 10,423 | 1,705 / 2,410 |
| Adaptive selection | 3 | 15 | 5 | 2,305 | 8,604 / 10,423 | 1,973 / 2,410 |

The first attempts differed by one fully connected board. The final selections differed by eight. Later search effort varied by board and policy, so the final gain cannot be attributed to sizing alone. On K28, for example, the first adaptive candidate left 67 connections open and the selected candidate closed all of them.

Neither final group increased any reported error category relative to its own input. K10 still had 40 reports of shorting items in the adaptive result, down from 52 in the R2 input check. On the 13 boards fully connected by both adaptive selection and the human reference, the router used 590 critical-net vias versus 368 in the reference. Narrow power traces on K06 and ground vias in exposed pads on K13 warrant engineering review.

## Data

[First-candidate controls](controls.csv) provide each board's grid and initial and optimized counts. [Per-board metrics](metrics.csv) contain the four comparison groups. The two R2 time columns repeat the board's cumulative search and elapsed time across variants. Count each board once when aggregating times.

## Experiment files

[Study](../articles/01/README.md) · [Offline report](report.html) · [Source notes](source/README.md) · [Net tables](nets/) · [Fixed boards](fixed/) · [Adaptive boards](adaptive/) · [Attempts](attempts.csv) · [Timings](timings.csv) · [Selection](selection.csv)
