# What 19 micrometres tell us about PCB autorouting

[PDF](article.pdf) · [Offline HTML](index.html) · [All three studies](../README.md)

*Part I · R2 on 30 KiCad designs · Written by Gemini 4 Neon, with data checks and English editing by Codex*

On K12, the four-layer ULX3S FPGA board, two adjacent BGA pads are 0.40 mm in diameter on a 0.80 mm pitch. That leaves 0.40 mm between their edges. Can a signal on a third net get through?

The default net class imported from the old project calls for a 0.30 mm track. Add 0.127 mm of clearance on either side and the required corridor is 0.554 mm wide. At the permitted minimum track width of 0.127 mm the envelope shrinks to 0.381 mm. **The centerline has 19 μm of freedom, just 9.5 μm on either side of the midpoint.**

![Figure 1. Cross-section between pads on K12. The lighter bands reserve clearance. Horizontal dimensions are drawn to scale.](figures/01.svg)

R2 searched on an 80 μm grid here. Put its origin at a pad center and five steps land exactly halfway to the next pad. Shift the nearest grid line by more than 9.5 μm and the same search misses that straight passage.

An earlier single-board trial had reached zero opens. Of its 3,098 segments, 2,377 were 0.10 mm wide and 22 were 0.125 mm. All 477 vias measured 0.40 mm across, below the 0.419 mm minimum. The connections were real. The router had access to space the rules excluded.

That discrepancy, and inconsistent recovery of legacy rules in the first batch, led to R2. We wanted to know how much of an apparent routing gain could come from the dimensions alone.

## What the router was allowed to change

The 30 boards range from two to twelve copper layers and from 33 to 4,216 pads. They start with 36,646 missing connections across 10,423 target nets. A name filter flags 2,410 of those nets for additional inspection. Pad density ranges from 1.36 per square centimetre on K01 to about 60.8 on K25.

Astra 6.3 wrote local C++17 and Python programs. KiCad 10.0.7 supplied the board API and command-line checks. The search used the placed boards and project rules. No third-party autorouter was involved. The human layouts were reserved for comparison.

R2 recovered settings from legacy .pro files, modern .kicad_pro files and any custom .kicad_dru rules. In **fixed** mode the router used the nominal dimensions of each net class, subject to board minima. The first **adaptive** pass chose a smaller set of dimensions for each net.

| Quantity | First adaptive pass |
|---|---|
| Track width | Aim for 0.16 mm on two layers or 0.10 mm on more layers. Respect the board minimum and cap the choice at the fixed width. |
| Via drill | Aim for 0.20 mm within the allowed range. |
| Via diameter | Respect minimum diameter and the annular ring on both sides of the drill. |
| Clearance | Keep the stricter of the board minimum and net-class requirement. |

The track could shrink without buying a single micrometre of extra clearance. That distinction matters at K12. It also matters on power boards where a legal minimum tells us little about temperature rise.

A net can start as several disconnected islands of copper. Joining two islands removes one open connection. The net counts as complete only when all its pads belong to one island. We report the fraction of initial connections closed (CCR), the fraction of target nets completed (NCR) and the corresponding rate for name-matched critical nets (CQR). The pooled rates weight larger boards more heavily. A fully connected board gets one vote regardless of size.

## How many millimetres is a via worth?

The base router first merges parts of a net that already touch. A Prim-style minimum spanning tree breaks the rest into connection tasks. The edge cost starts with Euclidean distance in millimetres and adds one when the endpoints have no usable layer in common. Short tasks go first. Multiplying the priority distance of a candidate critical net by 0.72 moves it up the queue. Large ground nets on four or more layers can reach an internal plane.

The eight-direction weighted A* search in classes.cpp charges 10 for an orthogonal step and 14 for a diagonal. Its distance estimate uses the larger grid displacement times 10 plus the smaller times four. The heuristic weight starts at 1.8 and drops to 1.4 on retry. The base solver can run three passes and reverse the order of failed tasks.

| Penalty | Grid pitch s in mm | Equivalent straight length |
|---|---:|---:|
| Bend | Integer part of 2.4 / s | About 0.24 mm |
| First-pass via | Integer part of 31 / s | About 3.1 mm |
| Retry via | Integer part of 16 / s | About 1.6 mm |

At 0.08 mm pitch, a straight millimetre costs 125. A five-millimetre detour costs 625. A pair of vias costs 774 on the first pass and 400 on retry. Even before bend penalties, inner-layer costs and legal landing sites enter the calculation, **the preferred route can reverse**.

### Giving a trapped pin an exit

An early short route can occupy the only escape from another pin. Searching every empty grid cell will never free it. Later solvers temporarily allowed conflicts, raised the cost of repeatedly contested locations and ripped up routes for another pass.

In the K28 solver extra28.cpp, the current congestion coefficient increases by 16 per iteration. A conflict adds 42 to track history or 140 to via history. Once conflicts disappear the solver enforces hard constraints. Other interventions included moving grid origins, changing pad access, adding pours and avoiding solder-mask openings on K12 and K20. Each intervention changes which routes can coexist.

## Two gains of roughly 850 connections

The first fixed and adaptive candidates used the same classes.cpp version and the same grid on each board. Only the track and via dimensions varied. The selected results also benefited from later changes to the solver, repair passes and candidate selection.

| Stage | Open | CCR | Full boards |
|---|---:|---:|---:|
| Fixed first pass | 4,010 | 89.06% | 2 |
| Adaptive first pass | 3,154 | 91.39% | 3 |
| Adaptive selection | 2,305 | 93.71% | 15 |
| Fixed selection, separate comparison | 3,670 | 89.99% | 7 |

![Figure 2. Reduction in opens by board. The lower panel counts search and repair records, including repairs that inherited an earlier route. Negative values indicate a regression.](figures/02.svg)

The sizing change removed 856 opens. The later work removed another 849. **The first gain completed one more board, the second completed twelve.** In the first comparison, 24 boards improved, five tied and K23 gained one open. Only K03 crossed zero.

K17 alone fell from 402 to 149 opens after moving to 0.10 mm tracks and 0.40/0.20 mm vias. That accounted for 29.56% of the first gain. Later work eliminated only four more. K25 and K29 each gained 91 connections without reaching zero.

K16, K22 and K27 started with identical dimensions and identical scores in both modes. Later work removed 55, 90 and 90 opens respectively. The two reductions of roughly 850 tell us when the gains appeared. They cannot split credit equally between geometry and algorithm design.

## Where the larger boards fell behind

| All 30 boards | CCR | NCR | CQR | Full | Full and zero errors |
|---|---:|---:|---:|---:|---:|
| Fixed | 89.99% | 73.67% | 70.75% | 7 | 4 |
| Adaptive selection | 93.71% | 82.55% | 81.87% | 15 | 5 |
| Human reference | 98.01% | 96.45% | 99.05% | 24 | 5 |

![Figure 3. Each column follows one board. A check means full connectivity. Numbers give remaining connections. Orange marks at least 200.](figures/03.svg)

| Boards | Initial opens | Full, fixed / adaptive / human | Adaptive / human CCR | Adaptive / human NCR |
|---|---:|---:|---:|---:|
| K01–10 | 2,908 | 6 / 9 / 9 | 98.62 / 99.97% | 96.56 / 99.88% |
| K11–20 | 10,852 | 1 / 5 / 8 | 93.91 / 99.94% | 82.31 / 99.94% |
| K21–30 | 22,886 | 0 / 1 / 7 | 92.99 / 96.85% | 80.89 / 94.29% |

K08 accounts for the only incomplete board in the first group under both adaptive and human routing, with 40 and one opens respectively. In the middle group fixed routing finished only K16. Adaptive selection added K11, K13, K15 and K18.

The last group accounts for 62.45% of all initial connections. None of its four twelve-layer boards finished in R2. K28, the sole success, received a dedicated negotiation solver and eleven search or repair records. The other nine got three each. K04 alone had 47.

The three groups produced 189, 94 and 38 records. Of the total 321, 155 candidates reached evaluation. A board's elapsed time ranged from 244.6 to 1,802.1 seconds, including queue time, with a median near 15 minutes 31 seconds. The final common recheck was separate. Shared development time was never isolated. Board size and tuning effort changed together.

## K12 and the eleven routes that had to come out

The narrower tracks really did pass between BGA pads. The selected adaptive board used 0.127 mm for all 4,002 segments. The human board used fifteen widths from 0.127 to 2.0 mm. The automatic solution kept using the width of the bottleneck after leaving it.

![Figure 4. The same top-layer window on ULX3S. Pads are beige, vias green and tracks orange. The viewer rounds coordinates to 0.01 mm. Other layers and filled zones are hidden. Open counts refer to the entire board.](figures/04.svg)

The first KiCad check of candidate escape0 reported 54 opens. It also reported 179 solder-mask bridge errors against 162 on the input. The following sequence records each check before removing flagged paths.

| Check | 1 | 2 | 3 | 4 | 5 |
|---|---:|---:|---:|---:|---:|
| Open connections | 54 | 59 | 64 | 64 | 65 |
| Mask bridge errors | 179 | 168 | 163 | 163 | 162 |
| Paths removed after check | 5 | 4 | 1 | 1 | 0 |

The fourth pass illustrates why counting removed routes does not tell us how many connections will reopen. One more route came out after the third check, but the open count stayed at 64. Only after eleven removals did the error count return to baseline. The score is 65 opens.

Matching a category count cannot establish that every old error stayed in the same place. For a design review, the next step would be to inspect the objects and coordinates associated with each report.

## K28 took 21 seconds to search and 132 to check

The first iteration of extra62 took 1.23 seconds. All planning tasks for 716 nets had a path. The solver also reported **1,508 paths in conflict**. Exporting every path at that point would have produced a board full of collisions.

![Figure 5. Solver iterations for extra62 on K28. The right panel enlarges the last six. Conflict counts and jobs without a path are internal measures. KiCad counts opens separately.](figures/05.svg)

At iteration five only 86 nets needed another pass and 40 paths conflicted. At iteration nine, three tasks still lacked paths and two paths conflicted. The next iteration found the three paths but pushed conflicts back to seven. At iteration twelve the last two nets were rerouted and both counters reached zero.

The solve took 21.05 seconds. Two KiCad checks took 74.96 and 57.24 seconds. Across K28's candidates, search consumed 141.10 seconds and candidate DRC consumed 832.13 seconds. One board used 38.26% of the entire batch's candidate DRC time.

Total search time across the experiment was 2,369 seconds, against 2,175 seconds of candidate DRC. Boards could run in parallel, so neither sum gives elapsed human time or model reasoning time.

The human files had 730 opens, 712 of them on K30. On K15 and K28 the selected router results reached zero while the archives retained one and three respectively. These are saved projects of unknown design duration. Their condition under a modern KiCad build affects every comparison with them.

## K17 connected both clock nets. What did that buy?

The eight-layer ButterStick board has 55 nets under /FPGA-DDR3L/. The reference completed all 55. R2 completed 28. Seven of the other 27 had some copper and 20 had zero measured track length. In the CK1, LDQS and UDQS pairs, only one side was complete.

CK0 offers a cleaner comparison because both layouts finished both sides.

| CK0 | N length | P length | Difference | N / P vias |
|---|---:|---:|---:|---:|
| Adaptive selection | 13.31 mm | 15.05 mm | 1.74 mm | 1 / 3 |
| Human | 31.80 mm | 31.80 mm | Under 0.001 mm | 2 / 2 |

![Figure 6. Each point is the total track length of a completed net. Orange counts give completed R2 nets over the group total. Incomplete nets are omitted.](figures/06.svg)

The two automatic clock routes are each less than half the length of the corresponding human route. A score that rewards short copper would favor them. An engineer looking at both sides together would ask about the 1.74 mm mismatch and asymmetric layer changes.

Across all 55 nets, the human board recorded 9,040 bends and R2 recorded 351. Some of that difference reflects unfinished work. Some reflects deliberate geometry. A timing budget, coupling checks and a model of propagation delay would be needed to determine whether either implementation works at the target rate.

## Four vias apart in total, hundreds apart by board

Only 13 boards were fully connected in both the adaptive and human groups. Restricting the geometry comparison to them avoids rewarding the omission of difficult routes.

| Shared boards | Adaptive | Human | Change |
|---|---:|---:|---:|
| Track length, mm | 44,184.0 | 49,424.1 | −10.60% |
| Bends | 15,908 | 16,864 | −5.67% |
| Vias | 4,259 | 4,255 | +0.09% |
| Critical-net length, mm | 9,153.0 | 10,255.8 | −10.75% |
| Critical-net vias | 590 | 368 | +60.33% |

![Figure 7. Ten boards used more vias and three used fewer. K16 added 283 and K18 saved 327. Their opposing changes nearly disappear in the aggregate.](figures/07.svg)

The full-name filter selected 375 likely critical nets. On K16 it included /mcu/usb/power/LED3 because the hierarchy contained “usb”. R2 used 13 vias on that 153.24 mm net. Rechecking only the last element of each previously selected name reduced the K16 count from 140 to 27 and the pooled count to 207. The via comparison narrowed to 350 versus 250, still a 40% difference. A leaf-name filter can miss real high-speed nets as well.

### Five clean boards on each side

Twenty-two inputs already had errors. Both adaptive and human routing produced five fully connected boards with zero reported errors. They shared K01, K02, K03 and K13. The fifth was K04 for R2 and K19 for the reference.

K10 finished with 40 shorting reports, down from 52 at input. K13 still needs an assembly review of ground vias in the U5 exposed pad. K06 had four Power-class nets with a nominal width of 0.40 mm, yet all 1,602 segments were 0.20 mm. Across the sample, 26 adaptive boards used a single track width, compared with one human board.

## What to freeze in the next experiment

Astra had seen the first round and could modify the program for individual boards. A one-hour ceiling did little to equalize effort when one project had 47 records and another had three. Even the best result on a large board could reflect a special solver rather than a general method.

The narrowest defensible conclusion concerns the first controlled pair of candidates. Keeping the grid and search implementation fixed while changing dimensions closed 856 additional connections. Only K03 crossed the finish line. The later tuning produced nearly the same improvement in connection count and twelve times the gain in finished boards.

R3 freezes the code, rules and candidate queue before the first board starts. It gives each board its own process and reads the best verified result at 5, 15, 30 and 60 minutes. K22 is a useful test. Even at nearly 98% connection completion in R2, it still has 41 opens. Can a preplanned search use the remaining time to close them?

R4 starts each board with a fresh Astra session and a common prompt. It has to design and build its own solver inside the same hour it uses for routing and verification. The comparison will show how much an agent can accomplish when it is allowed to decide what to try next.

K12's 19 μm corridor answers one narrow question about whether a trace fits. To decide where to widen it again, or how the two K17 clocks should travel together, the benchmark must give the router current, impedance and timing requirements and test those requirements explicitly.

### Inspect the evidence

[Open the R2 report](../../R2/report.html) · [First-pass controls](../../R2/controls.csv) · [All attempts](../../R2/attempts.csv) · [Selection records](../../R2/selection.csv) · [K12 comparison](../../viewer/K12/index.html?source=9&other=1) · [K17 clocks](../../viewer/K17/index.html?source=9&other=1&net=CK0)

## Appendix · Remaining connections by board

Both R2 columns use the selected result in their respective search mode. Initial counts refer to the unrouted input. Zero means every connection closed.

| Board | Design | Layers | Pads | Initial | Fixed | Adaptive | Human |
|---|---|---:|---:|---:|---:|---:|---:|
| K01 | ECC83-Tube-Amplifier | 2 | 33 | 20 | 0 | 0 | 0 |
| K02 | Complex-Hierarchy | 2 | 165 | 112 | 0 | 0 | 0 |
| K03 | PIC-Programmer | 2 | 247 | 125 | 0 | 0 | 0 |
| K04 | Interface-Board | 2 | 379 | 200 | 0 | 0 | 0 |
| K05 | RoyalBlue54L-Feather | 8 | 428 | 224 | 61 | 0 | 0 |
| K06 | MPPT-Solar-Charger | 2 | 494 | 318 | 6 | 0 | 0 |
| K07 | CM5-Minima | 6 | 633 | 387 | 27 | 0 | 0 |
| K08 | TinyTapeout-Demo | 4 | 757 | 615 | 90 | 40 | 1 |
| K09 | Opera-Cake | 4 | 801 | 334 | 0 | 0 | 0 |
| K10 | Hades-Flight-Controller | 4 | 867 | 573 | 0 | 0 | 0 |
| K11 | Neapolitan | 4 | 1034 | 619 | 54 | 0 | 0 |
| K12 | ULX3S | 4 | 1177 | 827 | 134 | 65 | 6 |
| K13 | DC-SCM-Breakout | 6 | 1290 | 863 | 38 | 0 | 0 |
| K14 | CIAA-NXP | 4 | 1482 | 1034 | 100 | 96 | 0 |
| K15 | Jetson-Nano | 8 | 1528 | 1006 | 101 | 0 | 1 |
| K16 | HackRF-One | 4 | 1639 | 1016 | 0 | 0 | 0 |
| K17 | ButterStick | 8 | 1639 | 1187 | 402 | 145 | 0 |
| K18 | LPDDR4-Tester | 8 | 2105 | 1331 | 54 | 0 | 0 |
| K19 | Video-Demo | 4 | 2118 | 1458 | 162 | 150 | 0 |
| K20 | TERES-A64 | 6 | 2118 | 1511 | 219 | 205 | 0 |
| K21 | Daisho-Mainboard | 8 | 2380 | 1644 | 254 | 178 | 0 |
| K22 | SODIMM-DDR5 | 12 | 2745 | 1915 | 41 | 41 | 0 |
| K23 | Jetson-Orin | 8 | 2827 | 1868 | 218 | 218 | 0 |
| K24 | CIAA-ACC | 12 | 3161 | 2240 | 209 | 203 | 0 |
| K25 | Glasgow-RevD1 | 6 | 3179 | 1948 | 211 | 59 | 0 |
| K26 | RDIMM-DDR4 | 12 | 3419 | 2209 | 158 | 49 | 0 |
| K27 | RDIMM-DDR5 | 12 | 3422 | 2544 | 68 | 68 | 7 |
| K28 | Amiga-2000-ATX | 4 | 3457 | 2638 | 122 | 0 | 3 |
| K29 | Amiga-2000 | 2 | 3838 | 2904 | 318 | 188 | 0 |
| K30 | Amiga-4000 | 4 | 4216 | 2976 | 623 | 600 | 712 |

[All boards](../../BOARDS.md) · [Measurement protocol](../../METHODS.md) · [Series index](../README.md)
