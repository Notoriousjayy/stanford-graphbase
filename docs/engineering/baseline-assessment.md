# Baseline assessment

Baseline: dcd2f0cb667b06dcbc5fdf37cffb40326bb76a99 (main).

The initial Makefile refers to flat paths that do not exist. The actual source inventory is documented in README. Eight implementation files, eight public headers, a monolithic legacy test executable, an example, PlantUML sources and a LaTeX study guide are present. No CI workflow was present in the inspected root. No independent upstream compatibility evidence exists.

Direct clone was blocked by DNS in the execution environment. The initial failure is established by source/path inspection, not an executed baseline build. CI is introduced to produce executable verification evidence. No test pass is claimed before observed execution.

This work package repairs the build paths, separates outputs, adds CMake, introduces a targeted allocator regression and makes graph lifecycle state independent of algorithm utility fields. Existing paths and diagrams remain unchanged intentionally; directory relocation is deferred to a separate reviewed change.
