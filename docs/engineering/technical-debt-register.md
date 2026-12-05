# Technical debt register

All dispositions below are implementation or inspection status, not verified test results.

| ID | Status | Evidence / remaining work |
|---|---|---|
| SGB-001 | Initial CI passed; strict follow-up pending | Make, CMake and example steps succeeded on initial commit |
| SGB-002 | Initial regression and sanitizers passed | reserve_arcs reserves complete pair; mixed boundary regression |
| SGB-003 | Open | save_graph assumes contiguous independent arc blocks |
| SGB-004 | Partially implemented | current graph reclamation and allocator switching; other ownership contracts require audit |
| SGB-005 | Open | deserialization dimensions, references, record lengths and structural validation |
| SGB-006 | Open | random generator infeasible specifications and retry bounds |
| SGB-007 | Partial | bounded compound ID formatting and regressions implemented; parser and other string operations remain open |
| SGB-008 | Open | shortest-path preconditions, arithmetic and queue invariants |
| SGB-009 | Open | legacy global state still non-reentrant; allocator cursors separated from utility fields |
| SGB-010 | Partial | vertex initialization and string pool bounds improved; full undefined behavior audit needed |
| SGB-011 | Open | data-model portability, integer widths and ABI policy |
| SGB-012 | Partial | core regression added; coverage, differential tests, fuzzing and module tests pending |

Additional finding: graph self-loop insertion previously lost one of the reciprocal records in the adjacency list. Regression checks both records. Existing legacy tests may fail for independent defects; do not remove or weaken them.
