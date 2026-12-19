# How reliably can an LLM-written router finish a board?

[PDF](article.pdf) · [Offline HTML](index.html) · [All three studies](../README.md)

*Part II · R3 on 30 KiCad projects · Draft by Astra 6.3, reviewed by Gemini Neon, checked and edited in English by Codex*

At 257.672 seconds, KiCad reported zero open connections. At the five-minute cutoff the scorecard still showed two.

The board was K28, Amiga-2000-ATX, with four copper layers, 3,457 pads and 2,638 initial opens. The first verified version arrived at 76.8 seconds with 109 left. The second passed at 177.6 seconds with just two.

Planning and search for the third version took 36.44 seconds. Its first design rule check (DRC) showed full connectivity with 42 seconds to spare, but also identified two dangling items. The program removed them, wrote the board again and repeated the check. The clock read 301.403 seconds when that finished. Connectivity and geometry measurement still required 11.48 seconds.

![Figure 1. Two DRC passes took 86.67 seconds in total. The third version became eligible at 312.914 seconds. The second version therefore represented K28 at five minutes.](figures/01.svg)

**Extending the cutoff from five minutes to an hour removed 410 more opens across 30 boards. Only the last two on K28 changed the count of finished boards.**

In Part I, an engineer could inspect a failure, change the algorithm and try again. Selecting among tuned adaptive results finished 15 boards. R3 sealed the program before the run. No model watched the results. No one added a rule for an individual board.

How much of the earlier development had made it into reusable code? And when a new candidate won on the whole-board score, which of the connections from the previous version survived?

## Where the last two connections were missing

The DRC report for the second version identified one gap on _VPA, from pad 1 of R105 to pad 2 of R1000. The other was on DRD1, from a via to pad 8 of U503. In each net, the pads still belonged to two separate copper islands.

![Figure 2. The same K28 window at the same scale. White dashes join reported endpoints. Colored lines project two nets across copper layers. Squares mark pads and rings mark vias. Other nets and filled zones are hidden.](figures/07.svg)

The third version completed both nets. _VPA went from eight vias to sixteen and DRD1 from six to fourteen. Together they gained sixteen vias. The entire board went from 3,049 vias to 3,047.

The two snapshots came from different search settings. The program chose between complete board files. A dashed line in the earlier report identifies a gap. It gives no prescription for where the replacement route should go.

### What the program could see

Before the run, Astra 6.3 at high reasoning effort designed and compiled a local router. The code, parameters, queue and protocol were hashed with SHA-256. Those hashes were checked again after execution. The human PCB files were opened for comparison only after all four checkpoints on all 30 boards had been sealed.

Each board started in a fresh Python process and separate directory. Its design inputs were the placed, unrouted board and matching project rules. General heuristics could examine net names, pad arrays, spacing and layer stacks. Board-specific branches keyed to project names or IDs were prohibited. No model calls, per-board instructions or state from previous boards entered the timed run.

The workspaces shared one machine. Separate processes did not enforce operating-system-level read isolation. The hashes provide an integrity check without an independent timestamp.

## Twelve chances and a stopping rule

For each net, search used the stricter of its class clearance and the board minimum. It could adjust track width, via diameter and drill size inside the effective rules and add ground copper under preset conditions. Placement and pad-to-net assignments were fixed. Explicit legacy values that disagreed with KiCad's modern import were migrated. KiCad applied custom rules during DRC.

The first candidate used a quick search. Later candidates changed grid pitch, seed, sizing policy and congestion negotiation. Negotiation temporarily allows competing paths to share space, raises the cost of contested cells and reroutes affected nets. A heuristic can align the grid to a pad array. It cannot recognize a particular project and load a special patch.

Each candidate had up to four write-and-check passes. The program could remove identified offending paths and dangling pieces before trying again. A verified partial result counted. Only zero opens counted as full connectivity.

### What validation actually certified

Only eight of the 30 inputs had zero DRC errors in KiCad 10.0.7. To keep all projects in the experiment, the protocol required that no error category increase over its input count and that identifiable new routes be free of reported errors. A disappearing old error could still mask a new one in the same category.

The clock started as the worker began processing its board. It included rule extraction, input DRC, search, writing, refilling zones, rollback and measurement. Compilation, advance copying, waiting for a worker and measuring the human reference were outside the interval.

The board order was shuffled. Up to four workers shared an i5-13500H machine with 16 GB of memory. Each board ran once. The four scores are nested observations of that run. A different workload might have changed K28's 12.914-second miss.

All 30 designs had participated in earlier development. The experiment measures consistency across these projects. Identifying which boards would finish again tomorrow requires repeated runs. Estimating performance on new projects requires a held-out set.

## The work left at 99%

At one hour, 1,941 of 36,646 initial connections remained open. The pooled connection completion rate (CCR) was 94.70%. On individual boards, 26 reached 95%, 19 reached 98% and 15 reached 99%.

Lower the threshold from 95% to 90% and the count stays at 26. K10 finished at 0%, K12 at 78.72%, K30 at 83.03% and K20 at 85.90%. These four boards accounted for 1,467 opens, or 75.6% of the total. The same four were already below 95% at fifteen minutes.

Of the fifteen boards above 99%, ten finished. The other five left 66 opens spread across 61 nets.

| Board | Initial opens | Final opens | Incomplete nets |
|---|---:|---:|---:|
| K15 Jetson-Nano | 1,006 | 7 | 7 |
| K18 LPDDR4-Tester | 1,331 | 3 | 3 |
| K22 SODIMM-DDR5 | 1,915 | 16 | 16 |
| K25 Glasgow-RevD1 | 1,948 | 19 | 14 |
| K26 RDIMM-DDR4 | 2,209 | 21 | 21 |

K26 completed 2,188 of 2,209 connections. Its 99.05% still left 21 different nets to investigate. Even K18's last three opens were on three separate nets.

A multipad net can occupy many isolated islands. Each merger removes one open. Only the last merger completes the net. R3 completed 9,233 of 10,423 initially incomplete nets, a pooled net completion rate (NCR) of 88.58%.

Only K01, K02 and K04 combined full connectivity with zero DRC errors. The other seven finished boards retained their input error counts, ranging from two on K07 and three on K28 to 51 on K05 and 62 on K09. Matching counts cannot identify which objects failed. Even on the three clean boards, electrical review must address warnings, disabled checks, current capacity, impedance, return paths and the manufacturing process.

## The group with the highest CCR finished one board

We retained the three groups of ten from Part I. Seven boards finished in the first group, but K10 contributed 573 opens by itself. The last group ranged from 2,380 to 4,216 pads. It closed 22,094 of 22,886 connections and finished only K28.

| Group | Initial opens | Final opens | CCR | NCR | Full |
|---|---:|---:|---:|---:|---:|
| K01–10 | 2,908 | 592 | 79.64% | 77.24% | 7 |
| K11–20 | 10,852 | 557 | 94.87% | 85.07% | 2 |
| K21–30 | 22,886 | 792 | 96.54% | 91.76% | 1 |

![Figure 3. Opens at each cutoff. Green marks full connectivity. The last column shows elapsed time at termination, rounded to seconds. Later checkpoints carry the best verified result forward.](figures/02.svg)

Giving every board equal weight yields an average CCR of 93.81%. Pooled CCR weights boards by initial connection count. An engineer taking over this batch would still need to open twenty projects to find missing connections.

## How many boards were still searching at fifteen minutes?

| Limit | Opens | CCR | NCR | Full | Full and clean | Stopped |
|---|---:|---:|---:|---:|---:|---:|
| 5 min | 2,351 | 93.58% | 85.77% | 9 | 3 | 13 |
| 15 min | 2,108 | 94.25% | 87.70% | 10 | 3 | 26 |
| 30 min | 2,031 | 94.46% | 87.86% | 10 | 3 | 29 |
| 60 min | 1,941 | 94.70% | 88.58% | 10 | 3 | 30 |

Eight boards improved between minutes five and fifteen. K17 fell from 117 to 40 opens and K14 from 104 to 44. Only K17, K23, K29 and K30 were still running at fifteen minutes. The first three never replaced their selected version again.

Ten workers stopped at full connectivity. Sixteen stopped after a plateau and four exhausted their twelve candidates. None consumed a full hour. The plateau rule required some prior progress, at least six attempts and four consecutive failures to reduce the best open count.

![Figure 4. Each bar shows opens in one candidate. The two panels use the same vertical scale. Dark bars set new records.](figures/06.svg)

K12 took 6.14 seconds to reduce 827 opens to 176. Its next five candidates all failed to improve on that. It stopped at 454 seconds with 137 of 287 target nets complete.

K17's second version had 117 opens. The next three were worse. Trial six got down to 113. **Those four connections bought the program another chance.** Trial seven reached 40. Had the sixth still shown 117, the program would have stopped before the seventh began.

To measure the opportunity cost of early stopping, keep the budget and queue fixed and disable only that rule. A longer deadline alone cannot restart an exited worker.

## The final 167 connections all came from K30

K30, Amiga-4000, has 4,216 pads and 881 target nets. It ran for 53 minutes and used all twelve attempts. Two extended searches ended in exceptions. Ten candidates passed validation and four held the lead at some point.

| Candidate | Verified at | Opens | Complete nets | Complete critical nets |
|---|---:|---:|---:|---:|
| t01 | 110 s | 672 | 500 | 10 |
| t05 | 1,179 s | 654 | 488 | 7 |
| t07 | 1,760 s | 595 | 517 | 10 |
| t09 | 2,345 s | 505 | 592 | 7 |

![Figure 5. Each change replaces a whole board. The three vertical scales are independent.](figures/03.svg)

Moving from t01 to t05 eliminated eighteen opens but completed twelve fewer nets and three fewer candidate critical nets. The program selected t05.

The ranking first minimizes opens. Ties are broken by completed nets, completed critical nets, dangling items, default dimensions, vias, length and bends, in that order. A one-connection lead settles the comparison before any other field matters.

The final switch, from t07 to t09, removed another 90 opens and increased the number of completed nets by 75. Yet among the 23 name-matched critical nets the count fell from ten to seven again. To see what those changes mean, match the net names across both files.

## Did the 75 additional nets include the ones already finished?

Of 881 target nets, 452 were complete in both versions and 224 in neither. The status of 205 nets changed.

![Figure 6. Follow each row from t07 into t09. The right matrix is the name-matched subset of the left. Counts are nets.](figures/08.svg)

The newer board completed 140 previously incomplete nets. **It also lost 65 that had already been connected.** The difference is 75. Of the ten previously completed critical nets, only three stayed complete. Seven were lost and four new ones gained.

CLK90A, CLK90B and ECLK were complete in t07 and each had one open in t09. CPUCLKA moved in the opposite direction. For an engineer starting with clock review, those names say more than the aggregate score about which version to open first.

The other 29 boards did not change during that switch. Across 2,410 candidate critical nets the completed count fell from 2,180 to 2,177. That single replacement explains the decline in pooled critical-net completion from 90.46% to 90.33% after thirty minutes, even as CCR and NCR rose.

K27 showed a similar trade. Moving from t06 to t07 reduced opens from 40 to 30 while completed critical nets fell from 307 to 292.

Name matching cannot establish priority. If a project has a list of nets that must remain complete, make that a condition of acceptance. Another option is to retain more than one candidate when the alternatives serve different engineering objectives.

## Three K10 submissions showed zero opens. Why did it score 573?

Of 199 attempts, 183 passed, four ended in exceptions and twelve were rejected. The exceptions occurred in extended searches on K21, K24 and K30. All twelve rejections came from K10, Hades-Flight-Controller.

K10 used its entire queue in 64 seconds. KiCad CLI reported zero opens on t07, t09 and t11. The initial shorting_items count was 100. Every candidate reported 104. Under the predeclared gate the scorer retained the input and recorded 573 opens at all four deadlines.

![Figure 7. The scored check and three later repeat checks are separate. Object pairs count unique combinations of implicated objects. Routing was not rerun.](figures/04.svg)

Did the router introduce four shorts? After sealing, the same input file and the same t07 file were each checked three times. The hashes stayed constant. The candidate returned 104 items on every check, involving 26 unique pairs. The input returned 76, 44 and 56 items, involving 19, 11 and 14 pairs respectively. All objects in those shorting reports were pads.

Each input recheck also listed 499 unconnected items. The CLI list is capped there. The score uses the pcbnew connectivity graph, which counted 573. The later checks establish variation in the input reports. They cannot identify its cause and do not change the official result.

K10 and K30 together account for 55.5% of the batch's remaining opens. On one the immediate priority is checking the acceptance baseline. On the other, ten versions passed and even the best retained more than five hundred opens. The same overall CCR conceals very different debugging tasks.

## R3 closed 364 more connections and finished five fewer boards

| Workflow | Opens | CCR | NCR | Full | Full and clean |
|---|---:|---:|---:|---:|---:|
| R2 adaptive selection | 2,305 | 93.71% | 82.55% | 15 | 5 |
| R3 at one hour | 1,941 | 94.70% | 88.58% | 10 | 3 |
| Human reference | 730 | 98.01% | 96.45% | 24 | 5 |

Across thirteen boards R3 removed 1,079 opens relative to R2. Ten tied and seven gained 715 opens. The balance was 364 fewer opens.

![Figure 8. Orange shows more opens under R3 and green fewer. K10 is clipped. Checks mark full boards. The grid labels small residual counts.](figures/05.svg)

All ten R3 successes had also finished in R2. Of the five boards that dropped out, K03, K13, K15 and K18 together had just 23 opens. K10 accounted for the rest. On K24 alone, R3 dropped from 203 to 49 opens. That improvement exceeded six times the residual on those four boards but added no full board to the score.

In the large group nine boards improved. K28 tied. Total opens fell from 1,604 to 792 and K28 remained the only completed board.

The projects were the same across rounds. The routing programs, per-board tuning, migration of old rules and acceptance checks differed. A paired comparison localizes changes. It cannot attribute the five lost boards to freezing the code alone.

## The extra copper on the human layouts

Rechecking the archived boards in the same KiCad version yielded 24 full boards and five clean ones. K30 alone accounted for 712 of 730 opens. K11 and K24 used saved pours. The original design hours are unknown.

The K28 human board had three opens. That leaves nine common full boards, including K11, on which to compare geometry.

| Nine common boards | R3 | Human | Difference |
|---|---:|---:|---:|
| Track length | 26.32 m | 30.90 m | −4.58 m |
| Bends | 9,047 | 8,857 | +190 |
| Vias | 2,252 | 2,071 | +181 |
| Critical-net vias | 362 | 174 | +188 |

Length includes arcs and excludes zone area and vertical via depth. Bends count non-collinear two-segment junctions on the same net and layer, plus arcs. K16 contributed 116 of the additional critical-net vias, with 213 versus 97. Part I showed how hierarchy can misclassify a K16 net. Before interpreting the count, check the actual net function, layer transitions and reference planes.

### What an hour bought

At fifteen minutes, 26 boards had reached 95% CCR, ten were fully connected and three were both full and clean. Those three lists of board IDs did not change over the next 45 minutes. For K30, keep the thirty-minute file as well as the final one and compare the clock nets.

In R4 each board gets an independent Astra session with the same starting prompt and no R3 source. Reading, writing code, compiling, routing, verification and repair must all fit in the hour.

Two lists will answer the first questions. How many of the sixteen boards that hit the R3 plateau can an agent finish by changing its method? How many of R3's ten successes will it lose while writing the program?

[Inspect the frozen run](../../R3/report.html) · [K10 repeat checks](../../R3/repeat.csv) · [K30 net transitions](../evidence/R3_K30_nets.csv) · [Compare K30 at 30 and 60 minutes](../../viewer/K30/index.html?source=5&other=6)

## Appendix · Remaining connections by board

Each R3 column uses the best candidate verified by that time. Initial counts refer to the unrouted input. Zero means every connection closed.

| Board | Design | Layers | Pads | Initial | 5 min | 15 min | 30 min | 60 min |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| K01 | ECC83-Tube-Amplifier | 2 | 33 | 20 | 0 | 0 | 0 | 0 |
| K02 | Complex-Hierarchy | 2 | 165 | 112 | 0 | 0 | 0 | 0 |
| K03 | PIC-Programmer | 2 | 247 | 125 | 4 | 4 | 4 | 4 |
| K04 | Interface-Board | 2 | 379 | 200 | 0 | 0 | 0 | 0 |
| K05 | RoyalBlue54L-Feather | 8 | 428 | 224 | 0 | 0 | 0 | 0 |
| K06 | MPPT-Solar-Charger | 2 | 494 | 318 | 0 | 0 | 0 | 0 |
| K07 | CM5-Minima | 6 | 633 | 387 | 0 | 0 | 0 | 0 |
| K08 | TinyTapeout-Demo | 4 | 757 | 615 | 15 | 15 | 15 | 15 |
| K09 | Opera-Cake | 4 | 801 | 334 | 0 | 0 | 0 | 0 |
| K10 | Hades-Flight-Controller | 4 | 867 | 573 | 573 | 573 | 573 | 573 |
| K11 | Neapolitan | 4 | 1034 | 619 | 0 | 0 | 0 | 0 |
| K12 | ULX3S | 4 | 1177 | 827 | 176 | 176 | 176 | 176 |
| K13 | DC-SCM-Breakout | 6 | 1290 | 863 | 9 | 9 | 9 | 9 |
| K14 | CIAA-NXP | 4 | 1482 | 1034 | 104 | 44 | 44 | 44 |
| K15 | Jetson-Nano | 8 | 1528 | 1006 | 7 | 7 | 7 | 7 |
| K16 | HackRF-One | 4 | 1639 | 1016 | 0 | 0 | 0 | 0 |
| K17 | ButterStick | 8 | 1639 | 1187 | 117 | 40 | 40 | 40 |
| K18 | LPDDR4-Tester | 8 | 2105 | 1331 | 3 | 3 | 3 | 3 |
| K19 | Video-Demo | 4 | 2118 | 1458 | 104 | 65 | 65 | 65 |
| K20 | TERES-A64 | 6 | 2118 | 1511 | 213 | 213 | 213 | 213 |
| K21 | Daisho-Mainboard | 8 | 2380 | 1644 | 29 | 29 | 29 | 29 |
| K22 | SODIMM-DDR5 | 12 | 2745 | 1915 | 16 | 16 | 16 | 16 |
| K23 | Jetson-Orin | 8 | 2827 | 1868 | 100 | 78 | 78 | 78 |
| K24 | CIAA-ACC | 12 | 3161 | 2240 | 49 | 49 | 49 | 49 |
| K25 | Glasgow-RevD1 | 6 | 3179 | 1948 | 46 | 19 | 19 | 19 |
| K26 | RDIMM-DDR4 | 12 | 3419 | 2209 | 21 | 21 | 21 | 21 |
| K27 | RDIMM-DDR5 | 12 | 3422 | 2544 | 42 | 30 | 30 | 30 |
| K28 | Amiga-2000-ATX | 4 | 3457 | 2638 | 2 | 0 | 0 | 0 |
| K29 | Amiga-2000 | 2 | 3838 | 2904 | 49 | 45 | 45 | 45 |
| K30 | Amiga-4000 | 4 | 4216 | 2976 | 672 | 672 | 595 | 505 |

[All boards](../../BOARDS.md) · [Measurement protocol](../../METHODS.md) · [Series index](../README.md)
