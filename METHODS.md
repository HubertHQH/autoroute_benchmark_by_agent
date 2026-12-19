# Measurement protocol and data guide

[Overview](README.md) · [R2](R2/README.md) · [R3](R3/README.md) · [R4](R4/README.md) · [Board comparison](BOARDS.md)

## Inputs and reference layouts

The benchmark starts with one placed, unrouted KiCad PCB from each of K01–K30. Boards range from 2 to 12 copper layers. Each project contributes its matching project settings and custom rules when present. The archived routed PCB is the human reference. Its design time, author experience and original KiCad environment are unknown.

All rounds used KiCad 10.0.7. Legacy project settings can load differently in modern KiCad. R2 reconstructed settings in its own project copies. R3 migrated explicit legacy net-class fields when needed and kept the values KiCad loaded for unspecified fields. R4 reused the R3 input and effective rules after checking hashes. Project net classes and custom rules can impose tighter constraints than the board minimum.

R3 measured the reference layouts after sealing all 30 routing runs. R4 reused these measurements. The reference checks refilled copper zones except on K11 and K24, which used saved fills. Six archived layouts had open connections under these conditions. The counts describe the files as measured here.

## Endpoints

| Measure | Calculation |
|---|---|
| Full | Count boards with zero remaining ratsnest connections. One missing connection still counts as incomplete. |
| Clean | Count full boards with zero enabled DRC violations of severity `error`. Warnings are separate. |
| Connection completion rate (CCR) | 100 × (1 − total remaining connections / total initial connections). |
| Net completion rate (NCR) | 100 × completed target nets / all target nets. A target has pads on separate copper islands in the input. Completion requires the same pad count and zero open connections on that net. |
| Critical-net completion | Apply the NCR calculation to 2,410 target nets selected by a case-insensitive name heuristic. A blank per-board rate means no matching targets. |
| Macro average | Compute the rate separately for each board, then give each board equal weight. The headline rates use pooled counts. |

KiCad's `GetUnconnectedCount(False)` supplies the uncapped connectivity count. The CLI can truncate its list of unconnected items at 499. R3 and R4 compare the two counts after capping both at 499, then score with the full count. Unconnected items are separate from DRC errors. The `capped` flag warns that a reported violation category may have reached a reporting limit.

The name filter includes clocks, memory signals, serial interfaces and common differential naming patterns. The R3/R4 expression is reproduced below.

```text
CLK|CLOCK|XTAL|OSC|USB|HDMI|DDR|DRAM|PCIE|PCI_E|MIPI|LVDS|DSI|CSI|RGMII|RMII|ETH_|MDI[0-3]|TMDS|DQS|SDRAM|SCK|SCLK|CAN[_+-]?[HL]$|(?:RX|TX|DP|DM)\d*[_+-]?[PN+-]$|[_/](?:D[+-]|DP|DM)$
```

Track length includes arcs, excludes vertical via travel and omits copper pours. Bends count non-collinear joins of two straight segments on the same layer and net, plus arcs. Geometry totals are most informative on boards that both methods fully connected. A shorter partial route may simply have left more work undone.

## Timed selection in R3 and R4

Each board had one run with checkpoints at 300, 900, 1,800 and 3,600 seconds. The queue used seed 6303 with up to four concurrent workers sharing host resources. The four snapshots are correlated observations from one run. A board that stopped early retained its best verified candidate.

1. Use the matching rules, refill and save the candidate, and run KiCad CLI DRC with `--all-track-errors`. Check placement, pad mapping, copper layer count and connectivity. R4 also checks the board-outline bounding box.
2. Reject candidates if any error category exceeds its input count or if the checker identifies an error on new routed copper. A lower total cannot compensate for an increase in another category. The comparison can miss changes of location or object within one category.
3. At each deadline, consider only candidates that passed verification by that time and reduced the input's remaining connections. Otherwise retain the input with zero progress.
4. Minimize the following rank in order. Ties go to the earlier verified candidate.

```text
[remaining, -completed_nets, -completed_critical_nets, dangling_items,
 nondefault_size_penalty, vias, length_mm, bends]
```

R3 derives the size penalty from the search mode. R4 inspects the actual dimensions. A verified candidate can still have unconnected nets or pre-existing errors. Disabled checks, exclusions and DRC reporting limits also restrict what a zero count establishes.

## Data guide

CSV files use UTF-8. Times within runs are seconds, dimensions are millimetres, rates are percentages and gains in rates are percentage points. Keep leading zeros in R4 candidate IDs. Blank fields denote missing or inapplicable values. The exports preserve original field names where possible.

| Files | Contents |
|---|---|
| [Summary](summary.csv) | Final pooled counts and rates for the five rows in the overview. |
| [R2 metrics](R2/metrics.csv) and [controls](R2/controls.csv) | Four rows per board. `initial`, `strict`, `result` and `reference` mean input, fixed, adaptive selection and human. `nd`, `crit`, `cv`, `cl`, `length`, `errors` and `types` give target nets, critical targets, critical vias, critical length, total length, error count and error categories. Controls compare first and selected candidates. |
| [R3 metrics](R3/metrics.csv) and [R4 metrics](R4/metrics.csv) | R3 has 180 rows with the budget in `group`. R4 has 300 rows including R3, input and reference, with `group` and `budget_min` separate. `initial`, `missing`, `targets`, `done`, `critical` and `cdone` are the six raw counts. `cc`, `nc` and `cq` are the corresponding rates. `drc_errors` excludes warnings. |
| [R3 verified](R3/verified.csv) and [R4 verified](R4/verified.csv) | One row per eligible verification event in time order within each board. `verified_s` controls inclusion. `sha256` identifies the scored board. R3 calls this time `commit_s` in its metrics. `carried` indicates an early stop. |
| [R3 summary](R3/summary.csv), [R4 summary](R4/summary.csv) and [paired differences](R4/paired.csv) | In R4 summaries, numeric series are agent minutes and `R3_` marks the frozen comparator. `reduction` is R3 minus R4 remaining connections. `full` and `clean` in the paired table are differences in board counts. |
| [R3 environment](R3/environment.json) and [R4 environment](R4/environment.json) | Recorded tools and hashes of the original frozen files. These identify the original runs, including the original-language protocol and prompt. They do not hash the English reports. |

The repository omits unrelated rounds, private session transcripts and machine-specific working directories. Some dictionary fields were converted to JSON and line endings normalized. The verification tables contain extracted ranks and timestamps. Verification checks consistency of these exports without replaying the model, executing the routers or independently inspecting PCB geometry. The original freeze hashes have no third-party timestamp or signature.

## Reading the board and net tables

The connection endpoint uses KiCad’s board-wide `GetUnconnectedCount(False)`. The [scorer](R3/source/engine/score.py) also visits pads on named nets and counts disjoint groups of connected pads. On a net, the open count is the number of these groups minus one. These two procedures can give different totals. Keep the board count for CCR and the target-net checks for NCR.

| Example | Board count | Sum of per-net opens |
|---|---:|---:|
| K07 input | 387 | 381 |
| K27 human reference | 7 | 4 |
| K30 human reference | 712 | 706 |
| K30 R3 at 60 min | 505 | 504 |
| K30 R4 at 5 min | 639 | 636 |
| K30 R4 at 15 min | 168 | 167 |

The [R2](R2/nets/), [R3](R3/nets/) and [R4](R4/nets/) tables preserve the exported values. Some net names have an apostrophe prefix for spreadsheet import, for example `'+3V3`. R4's `R3_open` and related fields refer to the frozen one-hour result. The four numeric prefixes refer to the independent agent. R3's four numeric prefixes refer to the frozen router.

[File verification](verify_files.py) independently tallies target and completed nets and the critical subset from the exports. This checks the published counts without rerunning KiCad or revalidating pad geometry. For R2 the published manifest identifies the archived selections. The R3 and R4 metrics also carry original board and project digests.
