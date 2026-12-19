# R4 source archive

The [manager](manager/) ran the experiment and independent checks. The [board directories](boards/) contain the Python, C and C++ source written in each session, including intermediate approaches. For example, compare [K20 local coordinates](boards/K20/experiment/src/exact.py) with [K20 search](boards/K20/experiment/src/fit.cpp). Reporting-only helpers with Chinese text were omitted. Some parsers rely on localized KiCad DRC strings, represented with Unicode escapes where equivalent.

These are historical experiment files. Many depend on Windows installation paths, KiCad bindings, the original directory tree, intermediate geometry or build products. Treat generated code as unreviewed. Some orchestration scripts launch external processes, consume model quota or overwrite working files. Inspect them before use in a disposable workspace. No source execution is needed to view the results or verify the published tables. Machine-local caches, transcripts, executables and scratch files are excluded.

[Round overview](../README.md) · [Offline report](../report.html) · [Project sources and terms](../../inputs/README.md)
