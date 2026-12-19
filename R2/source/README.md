# R2 source archive

The Python and C++ routing and tuning files record how the fixed and adaptive candidates were generated. Start with [classes.cpp](router/classes.cpp), [the negotiation solver](router/negotiate.cpp) and [the K28 solver](router/extra28.cpp).

These are historical experiment files. Many depend on Windows installation paths, KiCad bindings, the original directory tree, intermediate geometry or build products. Treat generated code as unreviewed. Some orchestration scripts launch external processes, consume model quota or overwrite working files. Inspect them before use in a disposable workspace. No source execution is needed to view the results or verify the published tables. Machine-local caches, transcripts, executables and scratch files are excluded.

[Round overview](../README.md) · [Offline report](../report.html) · [Project sources and terms](../../inputs/README.md)
