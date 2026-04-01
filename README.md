# Stanford GraphBase — C Implementation

A faithful C implementation of Donald E. Knuth's Stanford GraphBase, organized as a conventional C project:

- public headers in `include/`
- implementation files grouped by primary focus under `src/`
- PlantUML diagrams stored beside the implementation file they describe

No CWEB toolchain is required. A standard C99 compiler is sufficient.

## Quick Start

```bash
make
make test
make run-example
```

## Project Layout

```text
stanford-graphbase/
├── README.md
├── Makefile
├── include/
│   ├── gb_basic.h
│   ├── gb_dijk.h
│   ├── gb_flip.h
│   ├── gb_graph.h
│   ├── gb_io.h
│   ├── gb_rand.h
│   ├── gb_save.h
│   └── gb_sort.h
└── src/
    ├── application/
    │   └── example.c
    ├── algorithms/
    │   ├── gb_dijk.c
    │   ├── dijkstra_activity_diagram.puml
    │   ├── dijkstra_sequence_diagram.puml
    │   ├── doubly_linked_queue_activity_diagram.puml
    │   ├── doubly_linked_queue_sequence_diagram.puml
    │   ├── 128_bucket_queue_activity_diagram.puml
    │   ├── 128_bucket_queue_sequence_diagram.puml
    │   ├── gb_sort.c
    │   ├── gb_linksort_activity_diagram.puml
    │   └── gb_linksort_sequence_diagram.puml
    ├── core/
    │   ├── gb_graph.c
    │   └── gb_graph_class_diagram.puml
    ├── generators/
    │   ├── gb_basic.c
    │   ├── board_activity_diagram.puml
    │   ├── board_sequence_diagram.puml
    │   ├── complement_activity_diagram.puml
    │   ├── complement_sequence_diagram.puml
    │   ├── gunion_activity_diagram.puml
    │   ├── gunion_sequence_diagram.puml
    │   ├── product_activity_diagram.puml
    │   ├── product_sequence_diagram.puml
    │   ├── gb_rand.c
    │   ├── walker_activity_diagram.puml
    │   ├── walker_sequence_diagram.puml
    │   ├── random_graph_activity_diagram.puml
    │   ├── random_graph_sequence_diagram.puml
    │   ├── random_bigraph_activity_diagram.puml
    │   ├── random_bigraph_sequence_diagram.puml
    │   ├── random_lengths_activity_diagram.puml
    │   └── random_lengths_sequence_diagram.puml
    ├── io/
    │   ├── gb_io.c
    │   └── gb_io_state_machine_diagram.puml
    ├── persistence/
    │   ├── gb_save.c
    │   ├── save_graph_activity_diagram.puml
    │   ├── save_graph_sequence_diagram.puml
    │   ├── restore_graph_activity_diagram.puml
    │   └── restore_graph_sequence_diagram.puml
    ├── tests/
    │   └── test_graphbase.c
    └── utilities/
        ├── gb_flip.c
        ├── gb_flip_cycle_activity_diagram.puml
        ├── gb_flip_cycle_sequence_diagram.puml
        ├── gb_init_rand_activity_diagram.puml
        ├── gb_init_rand_sequence_diagram.puml
        ├── gb_unif_rand_activity_diagram.puml
        └── gb_unif_rand_sequence_diagram.puml
```

## Directory Conventions

### `include/`
All public `.h` files live in `include/`. Source files should include headers with:

```c
#include "gb_graph.h"
#include "gb_basic.h"
#include "gb_dijk.h"
```

Build commands should add `-Iinclude`.

### `src/<focus>/`
Implementation files are grouped by their primary concern.

| Directory | Purpose | Files |
|---|---|---|
| `src/core/` | foundational graph model, memory management, shared structures | `gb_graph.c` |
| `src/io/` | checksummed input and parsing | `gb_io.c` |
| `src/utilities/` | reusable support code | `gb_flip.c` |
| `src/algorithms/` | graph algorithms and algorithmic support logic | `gb_dijk.c`, `gb_sort.c` |
| `src/generators/` | graph generators and graph transformations | `gb_basic.c`, `gb_rand.c` |
| `src/persistence/` | save and restore logic | `gb_save.c` |
| `src/application/` | demo or executable entry points | `example.c` |
| `src/tests/` | test harnesses and verification programs | `test_graphbase.c` |

### PlantUML placement
Every PlantUML file lives beside the implementation file it documents.

Examples:

- `src/core/gb_graph.c` → `src/core/gb_graph_class_diagram.puml`
- `src/io/gb_io.c` → `src/io/gb_io_state_machine_diagram.puml`
- `src/algorithms/gb_dijk.c` → Dijkstra and queue diagrams in `src/algorithms/`
- `src/generators/gb_basic.c` → board/complement/gunion/product diagrams in `src/generators/`

## Module Overview

| Module | Header | Implementation directory | Purpose |
|---|---|---|---|
| `gb_graph` | `include/gb_graph.h` | `src/core/` | `Vertex`, `Arc`, `Graph` types; area-based allocation; graph construction; hash table support; graph lifecycle |
| `gb_io` | `include/gb_io.h` | `src/io/` | portable checksummed file I/O; character, number, and string parsing |
| `gb_flip` | `include/gb_flip.h` | `src/utilities/` | subtractive pseudo-random generator; platform-stable random support |
| `gb_sort` | `include/gb_sort.h` | `src/algorithms/` | six-pass radix-based linked-list sort |
| `gb_basic` | `include/gb_basic.h` | `src/generators/` | classical generators and graph transformations |
| `gb_rand` | `include/gb_rand.h` | `src/generators/` | random graph generators; Walker alias method |
| `gb_dijk` | `include/gb_dijk.h` | `src/algorithms/` | Dijkstra shortest-path algorithm with pluggable priority queues |
| `gb_save` | `include/gb_save.h` | `src/persistence/` | graph serialization and restoration |

## Include Dependencies

```text
gb_graph.h                  ← standalone
gb_io.h                     ← standalone
gb_flip.h                   ← standalone
gb_sort.h                   ← standalone
gb_basic.h   → gb_graph.h
gb_rand.h    → gb_graph.h
gb_dijk.h    → gb_graph.h
gb_save.h    → gb_graph.h
```

## Build and Compile Examples

### Compile a program against selected modules

```bash
gcc -O2 -Iinclude -o my_program \
  my_program.c \
  src/core/gb_graph.c \
  src/generators/gb_basic.c \
  src/algorithms/gb_dijk.c \
  -lm
```

### Compile the demo program

```bash
gcc -O2 -Iinclude -o example \
  src/application/example.c \
  src/core/gb_graph.c \
  src/generators/gb_basic.c \
  src/algorithms/gb_dijk.c \
  src/utilities/gb_flip.c \
  src/algorithms/gb_sort.c \
  src/generators/gb_rand.c \
  src/persistence/gb_save.c \
  src/io/gb_io.c \
  -lm
```

### Compile the test suite

```bash
gcc -O2 -Iinclude -o test_graphbase \
  src/tests/test_graphbase.c \
  src/core/gb_graph.c \
  src/io/gb_io.c \
  src/utilities/gb_flip.c \
  src/algorithms/gb_sort.c \
  src/generators/gb_basic.c \
  src/generators/gb_rand.c \
  src/algorithms/gb_dijk.c \
  src/persistence/gb_save.c \
  -lm
./test_graphbase
```

## Usage Example

```c
#include <stdio.h>
#include "gb_graph.h"
#include "gb_basic.h"
#include "gb_dijk.h"

int main(void) {
    Graph *g = complete(6);
    long d = dijkstra(g->vertices, g->vertices + 5, g, NULL);
    printf("distance = %ld\n", d);
    print_dijkstra_result(g->vertices + 5);
    gb_recycle(g);
    return 0;
}
```

## Convenience Macros

```c
complete(n)         /* K_n complete graph          */
circuit(n)          /* undirected cycle C_n        */
cycle(n)            /* directed cycle              */
transitive(n)       /* transitive tournament       */
empty(n)            /* n isolated vertices         */
petersen()          /* the Petersen graph          */
```

## Core Data Structures

```c
typedef struct vertex_struct {
    Arc  *arcs;
    char *name;
    util  u, v, w, x, y, z;
} Vertex;

typedef struct arc_struct {
    Vertex *tip;
    Arc    *next;
    long    len;
    util    a, b;
} Arc;
```

Standard iteration pattern:

```c
Vertex *v;
Arc *a;
for (v = g->vertices; v < g->vertices + g->n; v++)
    for (a = v->arcs; a; a = a->next)
        /* arc from v to a->tip, length a->len */;
```

## Tests

The test suite validates:

- pseudo-random generation
- graph core behavior
- hash table operations
- linked-list sorting
- graph generators and transformations
- random graph generation
- shortest paths
- save and restore
- integration behavior

The uploaded project README reports 49 passing tests, with dedicated coverage for `gb_flip`, `gb_graph`, `gb_sort`, `board`, `complement`, `product`, `gunion`, `gb_rand`, `gb_dijk`, `gb_save`, and an integration pass. fileciteturn7file1

## PlantUML Diagram Coverage

This project includes:

- activity and sequence diagrams for algorithm-oriented modules
- a class diagram for `gb_graph.c`
- a state machine diagram for `gb_io.c`

The uploaded diagram catalog enumerates diagrams for `gb_basic.c`, `gb_dijk.c`, `gb_flip.c`, `gb_rand.c`, `gb_save.c`, `gb_sort.c`, `gb_graph.c`, and `gb_io.c`; this README places those diagram files beside their corresponding implementation modules. fileciteturn7file2

## Portability

- Standard C99
- no external dependencies beyond libc and libm
- compatible with common Unix-like build flows
- stable header search path via `include/`
- predictable source layout for IDEs, documentation tools, and static analysis

## License

The original Stanford GraphBase is © 1993 Stanford University.
This translation is intended for educational and research use.
