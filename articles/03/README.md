# How complex a PCB can an independent LLM agent route in an hour?

[PDF](article.pdf) · [Offline HTML](index.html) · [All three studies](../README.md)

*Part III · R4 and the three-round comparison · Draft by Astra 6.3, reviewed by Gemini Neon, checked and edited in English by Codex*

Under U1 on the TERES-A64 motherboard, K20, a track passing between adjacent BGA pads on another net would run out of space by **0.52 micrometres**.

The pitch is 0.65 mm. The round pads measure 0.30 mm across, leaving a gap of 0.35 mm. A minimum-width track of 0.09652 mm with 0.127 mm clearance on either side needs 0.35052 mm. On K12 in Part I, a 19 µm margin rewarded a search grid aligned with the gap. Here even a perfectly centered track would violate clearance.

At 1,737 seconds an external check accepted version 013. One of K20’s 1,511 initial connections remained open, on /S0SDQ2. All 110 nets flagged as potentially critical were already connected.

![Figure 1. K20, top copper near U1. Both views use the same scale. Rings mark vias. Only the two routes involved in the exchange are shown. Follow the via at bottom right.](figures/01.svg)

In version 013, /S0SCS1 left H5 diagonally and reached a via at (139.436, 59.074) mm. In 014 the agent gave that site to /S0SDQ2 from H3. The track from H5 turned right to a different via. A small program written for those two escapes calculated the bends. At 1,901 seconds all 414 target nets were connected.

The human layout took less than 15 mm to join the same two data pins. The agent took 64 mm. Both routes earned the same connectivity score.

## The hour includes writing the router

Part II left us with two lists. Could an agent that could rewrite the algorithm finish any of the 16 boards on which R3 had stalled? How many of the ten boards R3 had finished would it lose while writing code?

R4 finished all 16 and kept all ten. Four more boards had exhausted R3’s schedule. R4 finished K10, K13 and K14, leaving 139 opens on K30. **Twenty-nine boards reached full connectivity. Eight also had zero reported DRC errors.**

Each of the 30 KiCad projects started in a fresh GPT-6.3 Astra session at high reasoning effort. Every session received the same prompt, its own unrouted board and rules, and empty submission and feedback directories. The agent had no R3 code, scores or human routes. It could vary track widths, drills and via diameters within the effective R3 rules. Existing zones, keepouts, placement and pad assignments had to stay intact.

The agent could write Python and C++, inspect and refill boards with KiCad, and revise its approach after external checks. The protocol prohibited network research, third-party routers, scripts from other boards and delegation. There was no follow-up prompt or manual editing.

The 3,600 seconds began before session launch. Model latency, reasoning, programming, compilation, routing, file output and independent verification all counted. Up to four boards shared one host. A file still in the verification queue at the cutoff could miss it.

The evaluator restored project naming and rules, refilled copper, ran DRC and counted opens with KiCad’s connectivity graph. It checked copper layer count, outline bounds, placement and pad mapping. An increase in any error category or an error involving a candidate track or via disqualified the file. Warnings were counted separately.

Fewest opens won. Ties favored more completed nets, more completed name-matched critical nets, fewer dangling warnings, default dimensions, fewer vias, shorter tracks and fewer bends, then earlier verification. The DDR line under U1 escaped the name filter.

The logs show 3,664 visible commands and 367 submissions, 349 accepted. They do not give an internal model request count. Sessions K06, K15, K22 and K23 terminated together before a host restart. All four already had verified full boards. Their scores were recovered without reruns. Excluding them leaves 25 of 26 full, including seven of eight in the complex group.

## Who had a complete board at five minutes?

At five minutes R3 had finished nine boards and R4 four. R4 trailed on 20 boards by open count. Much of the gap came from K21–K30, where R3 had 1,026 opens and R4 still had 3,134.

![Figure 2. Boards fully connected at left and total remaining connections at right. Each clock stops independently. Only verified results count. Early exits retain the best result so far.](figures/02.svg)

| Budget | R4 connections | R4 nets | R4 full and clean | R4 opens vs R3, fewer / equal / more |
|---|---:|---:|---:|---:|
| 5 min | 89.09% | 71.99% | 4 | 7 / 3 / 20 |
| 15 min | 98.31% | 94.97% | 6 | 16 / 10 / 4 |
| 30 min | 99.62% | 99.08% | 8 | 20 / 10 / 0 |
| 60 min | 99.62% | 99.10% | 8 | 20 / 10 / 0 |

By fifteen minutes R4 had caught up on all ten boards R3 would ever finish. K28, the opening example in Part II, was the last of the ten. The compiled program finished in 313 seconds. Reading the board and writing the code from scratch took the agent to 841 seconds, nearly nine minutes later.

Only two complex boards were complete at fifteen minutes. K21, K22, K24, K25, K26 and K27 followed in the next fifteen. In the final half hour, the entire batch lost just two opens, one each on K20 and K23. Each finished a board.

Pooled completion rose from 99.6152% to 99.6207%. Both round to 99.62%. The engineer looking for broken connections would have three boards to inspect at thirty minutes and one at sixty. These cutoffs sample one run per board. They cannot estimate repeat success.

## K20 went backwards by 190 connections

Version 001 routed shorter connections first with layered A* and a ground pour on In1.Cu. It left 274 opens. Aligning the BGA grid and allowing vias in pads in dense areas cut that to 165. Version 003 tried bidirectional search with congestion negotiation. More long routes conflicted and the count rose to 355. It passed verification because the regression introduced no new DRC errors.

The working notes record a return to one-way weighted search in 004. Version 005 removed blocking tracks individually and restored them if rerouting failed. Version 006 searched a larger area and added a second ground pour on In4.Cu. By second 877 it had 58 opens.

Later revisions recursively displaced blocking routes and changed via costs with local congestion. Version 008 had 41 opens and 12 dangling warnings. Version 009 read the actual ground polygons after refill, bridged islands with short tracks and removed backtracking segments. Eleven opens remained and the dangling warnings disappeared.

Two DDR connections survived to 012. The agent fixed escapes at H4 and nearby balls, then worked out diagonals under U1 opposite C29. It wrote a separate program for the two local escapes, placing bends directly between points on the 0.081 mm global search grid.

![Figure 3. The same endpoints of /S0SDQ2 at the same scale. Projections combine copper layers. Grid spacing is 2 mm. Track widths and via markers are enlarged.](figures/03.svg)

Zooming out reveals the price of the via exchange. Version 014 left the array and doubled back to U2. **The route measured 64.11 mm with six vias.** Five subsequent revisions took the board from 1,364 vias to 1,265 without changing that length or via count. The reference used 14.85 mm and two vias. Accepting the detour requires the rest of the data group, its strobe and the interface timing budget.

## K12 had 26 opens on just two nets

On ULX3S, the four-layer FPGA board from Part I, R2’s adaptive selection left 65 opens. R3’s first solution left 176. The next five failed to lower the count and the program stopped at 454 seconds.

By second 591, R4 had connected 285 of 287 target nets, including all 65 flagged nets. All 26 outstanding connections belonged to split power and ground copper. K12 used In1 for ground and In2 for 3.3 V. Both layers also carried signals. A single zone outline can yield several disconnected islands after KiCad clears the traces, pads and vias.

![Figure 4. Six K12 submissions. Between 005 and 006, +3V3 fell from 20 opens to three and GND from six to two. Neither net counted as complete until 010.](figures/04.svg)

The agent asked KiCad to refill, read the resulting polygons and rebuilt the graph linking pads, tracks, vias and copper islands. A search starting from several isolated islands at once looked for short bridges. At second 680 only five opens remained. The completed net count was still 285.

Four revisions later it connected the remaining points around J2 and RP3. The first full board passed at second 795. The agent later widened about 883 mm of power and ground tracks to 0.15–0.60 mm. In Part I, R2 used 0.127 mm for all 4,002 segments on this board.

Widening can also sever a connection. On K20 it isolated ground near C166. The agent kept some inner-layer tracks there at their earlier width. Inspection of track coordinates alone would have missed what happened to the refill. K20 still carried 43 errors and 621 warnings. Via-in-pad filling, capping and registration also need review with the fabricator.

## Which twelve-layer board took longest?

The prespecified complex group K21–K30 spans 2,380 to 4,216 pads. R3 finished one board and R4 nine. All four twelve-layer boards finished, including K26 and K27 with zero DRC errors.

![Figure 5. Time of the first verified full route for K21–K30. Green indicates a final board with zero errors. Hollow markers denote later interruptions. The last column includes inherited errors.](figures/05.svg)

Of K22, K24, K26 and K27, K26 took longest at about 28 minutes 44 seconds. Across the whole group, eight-layer K23 took the longest. Two-layer K29 had 1,011 more pads and finished about 28 minutes earlier.

K23 version 004 reached 90 opens but failed with three hole-clearance errors and one coincident hole. Version 005 kept 90 and passed. Version 006 got down to 60. Submitted at second 856, it cleared verification at 901.6 seconds. The fifteen-minute score stayed at 90.

By 010 all 355 flagged nets were complete. Version 011 left only /Supply/5V_OUT. The notes describe a narrow passage shared with a feedback trace near pad 2 of C153. Another 346 seconds elapsed before 012 finished. That supply path warrants inspection even after every flagged net has turned green.

Across the group, R4 completed 99.39% of 22,886 initial connections, 6,328 of 6,422 target nets and 1,519 of 1,520 flagged nets.

## What changed after the first full route?

On the twelve-layer RDIMM-DDR5 board K27, version 001 crossed a U.FL footprint keepout. Version 005 reduced 2,544 opens to 149, but hole clearance, copper clearance and short circuits around footprint copper and net ties disqualified it too.

The agent added footprint copper to the obstacle model and narrowed the VDC zone on In8. It used areas outside power regions on In8 and In5 for signals, recursively moving obstacles and restoring routes on failure. Version 008 passed at 1,131 seconds. All 657 target nets were connected.

The selected board had 2,036 vias, 21.61 metres of tracks, zero DRC errors and 202 warnings. Later revisions matched polarities by name, tried to keep them close on the same layer and added length locally to shorter legs. Some pairs still separated along the way. DDR5 group timing, characteristic impedance and power integrity were outside the checks.

K27’s first full route had used 2,217 vias. To see how often the agent kept working, we saved the first full result on each board and compared it with the selected file.

| Across 29 fully connected boards | Observation |
|---|---:|
| Boards with a later verified full submission | 28 |
| Boards with fewer vias in the selected file | 25 |
| Total vias at first full connectivity | 27,039 |
| Total vias in selected files | 21,520 |

Selection itself favors fewer vias after higher-priority metrics tie. Some revisions also changed zone assignments or widths. The reduction of 5,519 vias alone tells us little about return paths.

Move the starting point further back. Keeping only the first accepted submission that reduced opens leaves 9,912 outstanding connections across 30 boards. Only K01, K02 and K03 were full. Another 26 finished later. The prompt encouraged early partial submissions, and the agents chose different times to submit. This comparison mixes the value of iteration with submission strategy.

## Why K30 kept 139 opens

The four-layer Amiga-4000 was the only unfinished board. R2 left 600 opens and R3 left 505. At 1,257 seconds R4 reached 139. All eighteen accepted submissions from 007 to 024 held that number.

Later versions merged duplicate paths, reused through holes and revised power-plane partitions. The via count fell from 3,145 at thirty minutes to 2,523 at sixty. All 94 incomplete nets stayed on the list.

The agent also submitted a list of pads. We reopened the input in KiCad and matched the net names and coordinates in the version 024 unconnected report. All 139 entries mapped one-to-one to 139 top-layer pads just 0.001 mm across.

![Figure 6. Two input geometries at different scales. Red dots enlarge the tiny pad centers. Green marks rectangular pads. The dashed boundary on the right is 0.2 mm from the copper edge.](figures/06.svg)

Of those centers, 120 lie on other copper. Pad 1 of R401 belongs to VREF but its center lies inside pad 2 of C405 on +AV. Among the other 19, C485.2 was farthest from its listed obstacle. Its center was 0.198119 mm from the edge of U459.9. Even adding its own 0.0005 mm radius leaves a shortfall of 0.001381 mm against 0.2 mm.

The obstacles are rectangular pads present on the input, some without an assigned net. The protocol fixed their positions and assignments. Before routing again, an engineer should inspect the footprint definitions and netlist to establish the purpose of the tiny pads. We verified these local distances. A general impossibility proof would need to cover every permitted approach. All 139 opens count against R4.

## Back to the CK0 clock pair

On the ten boards both R3 and R4 finished, R4 reduced the combined via count from 5,299 to 3,263, track length from 97.47 to 94.49 metres and bends from 29,683 to 13,434. Matching R4 to the human archive instead gives 24 fully connected boards, including seven complex designs.

| Across 24 matched boards | R4 | Human archive |
|---|---:|---:|
| Track length | 291.37 m | 343.80 m |
| Bends | 62,873 | 171,373 |
| Vias | 15,972 | 20,272 |
| Vias on flagged nets | 2,900 | 2,735 |

R4 saved 4,300 vias overall and used 165 more on flagged nets. The roughly 52-metre difference in planar track length excludes pours and vertical via travel. The total cannot tell us how much copper a pour replaced or how much length the designer added for matching.

![Figure 7. K17 CK0 at a common scale. N is green, P orange. Rings mark vias. Lengths in millimetres sum tracks on each net and exclude via depth.](figures/07.svg)

In Part I both legs of K17’s CK0 were connected with about 1.74 mm difference. Under R3 the gap was 2.45 mm. Under R4 it was 3.96 mm. Both R4 and the human archive used two vias per leg.

At five minutes R4 already had both legs connected within 0.30 mm while the board still had 154 opens. The clock match deteriorated as the board approached full connectivity. To protect that early match, the evaluator would need a tolerance for this pair.

## Which of the 337 pairs drifted further apart?

We looked for positive and negative net names with both legs connected in both layouts. Twelve of the 24 matched boards yielded 337 candidate pairs. Across those pairs, the median absolute track-length difference was 0.456 mm in R4 and 0.025 mm in the human archive. **R4 had the larger difference on 247 of 337 pairs.**

![Figure 8. Each row represents one board. The horizontal axis gives the median absolute difference between the two legs, in millimetres. K23 contributes 99 pairs.](figures/08.svg)

Giving each board one vote, R4 had the larger median on eight of twelve. For K17’s 24 pairs the medians were 0.704 and 0.003 mm respectively. K22 went the other way. Its 37 pairs had medians near 0.021 and 0.136 mm.

K23 alone supplies almost 30% of all pairs. Computing a separate median for each board keeps the most pair-rich designs from dominating the comparison.

Converting geometric mismatch to receiver skew requires the stackup, propagation velocity on each layer, via transitions and package paths. The name filter may miss pairs with unfamiliar names and include signals with no matching requirement. No interface tolerances were applied, so these counts cannot give a failure rate.

For acceptance testing, the engineer would supply an explicit pair list, start and end pins, rules for following series components and branches, and a tolerance for each group.

## What the three rounds tell us together

Twice in this series, a summary number gave a misleading impression. From R2 to R3, 364 opens disappeared while five fewer boards finished. In R4’s final half hour only two opens disappeared and two more boards finished.

| Same 30 projects | Opens | Connections | Nets | Full | Full and clean |
|---|---:|---:|---:|---:|---:|
| R2 adaptive selection | 2,305 | 93.71% | 82.55% | 15 | 5 |
| R3 frozen, 60 min | 1,941 | 94.70% | 88.58% | 10 | 3 |
| R4 agent, 60 min | 139 | 99.62% | 99.10% | 29 | 8 |
| Human archive | 730 | 98.01% | 96.45% | 24 | 5 |

Connection rates pool 36,646 initial connections. Net completion requires every pad on a net to connect and uses 10,423 target nets. Giving boards equal weight instead yields 99.84% mean connection completion for R4. Several of the 94 incomplete nets on K30 need more than one connection.

![Figure 9. Each column follows the same board across workflows. Checks mean zero opens. Gray indicates outstanding connections. R2 selects among attempts. R3 and R4 use one hour. The archive was untimed.](figures/09.svg)

At one hour R4 had fewer opens than R3 on 20 boards and tied on ten. Among the ten complex boards, the count fell from 1,604 in R2 to 792 in R3. Both finished only K28. In R4 all 139 opens were on K30.

The archived human files have no recorded labor budget. K11 and K24 used saved fills and the others were refilled. K30 alone contributed 712 of 730 opens. A score of 29 versus 24 tells us how many archived files met this particular check. It cannot rank an agent against engineers given the same brief and time.

## What changed between experiments?

**Part I asked how far dimensions alone could take us.** With the same program and grid on the first pass, fixed sizing left 4,010 opens and adaptive sizing 3,154. That gain of 856 raised the full count from two to three. Board-specific tuning and selection removed another 849 and raised the count from three to fifteen.

Effort varied widely. Every complex board except K28 had just three attempt records. Median elapsed time per board was about fifteen and a half minutes including queue time. Common rescoring was separate and shared development work had no individual clock. The data leave open how much more tuning could have helped the large boards.

**Part II asked how much of that experience survived in a program.** R3 compiled the strategies ahead of time and made no model calls during routing. Each board could try up to twelve candidates. After progress and at least six attempts, four consecutive failures to lower the best open count triggered a stop.

Twenty-six boards had stopped by minute fifteen. Waiting another 45 minutes gave K30 a better candidate. The stopped K12 process would never try a new way to bridge ground. That was the reason for Part II’s suggestion to inspect results at fifteen minutes.

**Part III gave each session the next decision and permission to edit code.** At five minutes R4 trailed R3 by five full boards. At fifteen it led by ten. Between fifteen and thirty minutes the complex group went from two full boards to eight. Ending at fifteen would have missed nine eventual completions.

K12 read actual fill polygons. K20 computed bends around two particular balls. K27 changed the extent of a local power zone. K30 identified the obstacle at each remaining pad. These decisions changed what the program read, where it searched, how it used a layer and what diagnostic evidence it returned.

R3 and R4 also differed in algorithm, attempt count, stopping policy and development cost. R4 added outline-bounds and copper-error checks and inspected actual dimensions. The jump from ten to 29 cannot isolate those effects.

A follow-up could give three groups the same solver, feedback and clock. One runs a fixed schedule, one lets the model choose calls, and one also permits code changes. Repeat on held-out boards and report time, service use, full runs and constraint violations per board. All 30 boards here had featured in earlier development. Isolating sessions did not make the dataset new.

## Which trace would you inspect first?

The most layers we can document here are twelve. K27 has 3,422 pads and 657 target nets. In one hour its session read the design, wrote a program, responded to rejected submissions, reallocated power copper and passed independent connectivity checks. The final file still carries 202 warnings.

Twenty-two inputs already had DRC errors. R4 finished all eight error-free inputs with zero errors. K10 failed every R3 candidate because the short-circuit count exceeded the input baseline. The full R4 file still reports 121 errors. In light of the repeated checks in Part II, a fall from 100 reported shorts to 76 cannot establish 24 repairs.

Return to K20. Highlight /S0SDQ0 through /S0SDQ7 together between U1 and U2. The cost of the via exchange becomes visible immediately.

![Figure 10. Each row compares total planar track length on one net. Values at right are R4 and the human archive. Both boards connect all eight lines. The name filter missed all eight.](figures/10.svg)

Seven R4 routes measure 10.70–13.61 mm. DQ2 measures 64.11 mm. The human routes fit between 14.75 and 15.16 mm. The unrounded spreads are **53.41 mm and 0.42 mm**. Deciding whether DQ2 can stay requires the strobe, package delay, actual stackup and timing budget.

Part I began with 19 µm to spare. Part III found a channel 0.52 µm too narrow. The agent could rewrite its solver and persuade a neighboring trace to give up its via. The next file I would hand it is the timing budget for those eight lines.

[Open the R4 report](../../R4/report.html) · [Inspect K20](../../viewer/K20/index.html?source=0&other=1&net=S0SDQ2) · [Compare the eight data lines](../evidence/K20_DQ.csv) · [Check the K30 pads](../evidence/K30_review.csv)

## Appendix · Remaining connections by board

R2 uses the adaptive selection. R3 and R4 use the one-hour cutoff. Initial counts refer to the unrouted input. Zero means every connection closed.

| Board | Design | Layers | Pads | Initial | R2 | R3 | R4 | Human |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| K01 | ECC83-Tube-Amplifier | 2 | 33 | 20 | 0 | 0 | 0 | 0 |
| K02 | Complex-Hierarchy | 2 | 165 | 112 | 0 | 0 | 0 | 0 |
| K03 | PIC-Programmer | 2 | 247 | 125 | 0 | 4 | 0 | 0 |
| K04 | Interface-Board | 2 | 379 | 200 | 0 | 0 | 0 | 0 |
| K05 | RoyalBlue54L-Feather | 8 | 428 | 224 | 0 | 0 | 0 | 0 |
| K06 | MPPT-Solar-Charger | 2 | 494 | 318 | 0 | 0 | 0 | 0 |
| K07 | CM5-Minima | 6 | 633 | 387 | 0 | 0 | 0 | 0 |
| K08 | TinyTapeout-Demo | 4 | 757 | 615 | 40 | 15 | 0 | 1 |
| K09 | Opera-Cake | 4 | 801 | 334 | 0 | 0 | 0 | 0 |
| K10 | Hades-Flight-Controller | 4 | 867 | 573 | 0 | 573 | 0 | 0 |
| K11 | Neapolitan | 4 | 1034 | 619 | 0 | 0 | 0 | 0 |
| K12 | ULX3S | 4 | 1177 | 827 | 65 | 176 | 0 | 6 |
| K13 | DC-SCM-Breakout | 6 | 1290 | 863 | 0 | 9 | 0 | 0 |
| K14 | CIAA-NXP | 4 | 1482 | 1034 | 96 | 44 | 0 | 0 |
| K15 | Jetson-Nano | 8 | 1528 | 1006 | 0 | 7 | 0 | 1 |
| K16 | HackRF-One | 4 | 1639 | 1016 | 0 | 0 | 0 | 0 |
| K17 | ButterStick | 8 | 1639 | 1187 | 145 | 40 | 0 | 0 |
| K18 | LPDDR4-Tester | 8 | 2105 | 1331 | 0 | 3 | 0 | 0 |
| K19 | Video-Demo | 4 | 2118 | 1458 | 150 | 65 | 0 | 0 |
| K20 | TERES-A64 | 6 | 2118 | 1511 | 205 | 213 | 0 | 0 |
| K21 | Daisho-Mainboard | 8 | 2380 | 1644 | 178 | 29 | 0 | 0 |
| K22 | SODIMM-DDR5 | 12 | 2745 | 1915 | 41 | 16 | 0 | 0 |
| K23 | Jetson-Orin | 8 | 2827 | 1868 | 218 | 78 | 0 | 0 |
| K24 | CIAA-ACC | 12 | 3161 | 2240 | 203 | 49 | 0 | 0 |
| K25 | Glasgow-RevD1 | 6 | 3179 | 1948 | 59 | 19 | 0 | 0 |
| K26 | RDIMM-DDR4 | 12 | 3419 | 2209 | 49 | 21 | 0 | 0 |
| K27 | RDIMM-DDR5 | 12 | 3422 | 2544 | 68 | 30 | 0 | 7 |
| K28 | Amiga-2000-ATX | 4 | 3457 | 2638 | 0 | 0 | 0 | 3 |
| K29 | Amiga-2000 | 2 | 3838 | 2904 | 188 | 45 | 0 | 0 |
| K30 | Amiga-4000 | 4 | 4216 | 2976 | 600 | 505 | 139 | 712 |

[All boards](../../BOARDS.md) · [Measurement protocol](../../METHODS.md) · [Series index](../README.md)
