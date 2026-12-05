# Stanford GraphBase — C Implementation

An educational C99 adaptation of Donald E. Knuth's Stanford GraphBase. Upstream compatibility has not yet been established through differential testing. The original source is available at [Stanford GraphBase](https://cs.stanford.edu/~knuth/sgb.html).

## Build and verify

```sh
make
make regression
make test
make run-example
make sanitize
cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build/cmake
ctest --test-dir build/cmake --output-on-failure
```

Outputs are under build/. The core uses libc and libm. The original test suite remains intact; its success is not assumed. See [CI](../../actions) for observed results.

## Module inventory

| Module | Implementation |
|---|---|
| Graph representation | src/core/gb_graph.c |
| Input processing | src/io/gb_io.c |
| PRNG | src/flip/gb_flip.c |
| Sorting | src/algorithms/gb_sort.c |
| Classical generators | src/basic/gb_basic.c |
| Random generators | src/generators/gb_rand.c |
| Shortest paths | src/dijk/gb_dijk.c |
| Serialization | src/io/gb_save.c |

Public headers are under include/. Existing PlantUML diagrams are retained in src/. The example is src/application/example.c; the legacy tests are src/core/test_graphbase.c; new regressions are under tests/regression/.

## Status and limitations

This repository is being stabilized. Do not use it with untrusted graph files or as a production library until persistence, parsing, algorithm and verification defects are resolved. APIs use shared mutable state and are not thread-safe. The Graph struct now includes internal allocation cursors; rebuild consumers when updating.

- [Baseline assessment](docs/engineering/baseline-assessment.md)
- [Technical debt](docs/engineering/technical-debt-register.md)
- [Source register](docs/engineering/source-register.md)
- [Study sequence](graphbase-graph-theory-study-sequence.tex)

## Provenance

Original Stanford GraphBase copyright © 1993 Stanford University. Existing attribution is retained. Upstream redistribution terms and derivative licensing remain under review; no new license is asserted.
