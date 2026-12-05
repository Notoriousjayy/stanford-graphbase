/*
 * gb_graph.h — Core data structures for the Stanford GraphBase
 *
 * Derived from Donald E. Knuth's gb_graph.w (© Stanford University 1993).
 * Defines Vertex, Arc, Graph records; area-based memory management;
 * graph construction primitives; and a vertex hash table.
 */

#ifndef GB_GRAPH_H
#define GB_GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ── Fundamental types ─────────────────────────────────────────────── */

typedef unsigned long siz_t;

typedef union {
    struct vertex_struct *V;
    struct arc_struct    *A;
    struct graph_struct  *G;
    char                 *S;
    long                  I;
} util;

typedef struct vertex_struct {
    struct arc_struct *arcs;
    char              *name;
    util u, v, w, x, y, z;
} Vertex;

typedef struct arc_struct {
    struct vertex_struct *tip;
    struct arc_struct    *next;
    long                  len;
    util a, b;
} Arc;

struct area_pointers {
    char                   *first;
    struct area_pointers   *next;
};
typedef struct area_pointers *Area[1];

#define init_area(s) (*(s) = NULL)

#define ID_FIELD_SIZE 161

typedef struct graph_struct {
    Vertex *vertices;
    long    n;
    long    m;
    char    id[ID_FIELD_SIZE];
    char    util_types[15];
    Area    data;
    Area    aux_data;
    util uu, vv, ww, xx, yy, zz;
    /* Internal allocation cursors; never serialized as utility fields. */
    Arc *allocator_next_arc, *allocator_end_arc;
    char *allocator_next_string, *allocator_end_string;
} Graph;

/* ── Panic / error codes ───────────────────────────────────────────── */

#define alloc_fault       (-1)
#define no_room             1
#define early_data_fault   10
#define late_data_fault    11
#define syntax_error       20
#define bad_specs          30
#define very_bad_specs     40
#define missing_operand    50
#define invalid_operand    60
#define impossible         90

/* ── Global variables ──────────────────────────────────────────────── */

extern long verbose;
extern long panic_code;
extern long gb_trouble_code;
extern long extra_n;
extern char null_string[];
extern siz_t edge_trick;

/* ── Memory management ─────────────────────────────────────────────── */

extern char *gb_alloc(long n, Area s);
extern void  gb_free(Area s);

#define gb_typed_alloc(n, t, s) \
    ((t *)gb_alloc((long)((n) * sizeof(t)), (s)))

/* ── Graph construction (Procrustean short names) ──────────────────── */

#define gb_new_graph gb_nugraph
#define gb_new_arc   gb_nuarc
#define gb_new_edge  gb_nuedge

extern Graph *gb_new_graph(long n);
extern void   gb_new_arc(Vertex *u, Vertex *v, long len);
extern Arc   *gb_virgin_arc(void);
extern void   gb_new_edge(Vertex *u, Vertex *v, long len);
extern char  *gb_save_string(char *s);
extern void   switch_to_graph(Graph *g);
extern void   gb_recycle(Graph *g);

extern void   make_compound_id(Graph *g, char *s1, Graph *gg, char *s2);
extern void   make_double_compound_id(Graph *g, char *s1, Graph *gg,
                                      char *s2, Graph *ggg, char *s3);

/* ── Hash table ────────────────────────────────────────────────────── */

#define hash_link  u.V
#define hash_head  v.V

extern void    hash_in(Vertex *v);
extern Vertex *hash_out(char *s);
extern void    hash_setup(Graph *g);
extern Vertex *hash_lookup(char *s, Graph *g);

/* ── Bipartite helper ──────────────────────────────────────────────── */

#define n_1             uu.I
#define mark_bipartite(g, n1) ((g)->n_1 = (n1), (g)->util_types[8] = 'I')

#ifdef __cplusplus
}
#endif

#endif /* GB_GRAPH_H */
