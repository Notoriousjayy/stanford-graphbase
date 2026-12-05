/*
 * gb_graph.c — Core data structures for the Stanford GraphBase
 *
 * Derived from Donald E. Knuth's gb_graph.w (© Stanford University 1993).
 */

#include "gb_graph.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* ── Global variables ──────────────────────────────────────────────── */

long  verbose         = 0;
long  panic_code      = 0;
long  gb_trouble_code = 0;
long  extra_n         = 4;
char  null_string[1]  = {'\0'};
siz_t edge_trick;

/* ── Private state ─────────────────────────────────────────────────── */

static Arc   *next_arc;
static Arc   *bad_arc;
static char  *next_string;
static char  *bad_string;
static Arc    dummy_arc[2];
static Graph  dummy_graph;
static Graph *cur_graph = &dummy_graph;

/* ── Memory allocation ─────────────────────────────────────────────── */

char *gb_alloc(long n, Area s)
{
    long m = sizeof(char *);
    Area t;
    char *loc;

    if (n <= 0 || n > 0xffff00 - 2 * m) {
        gb_trouble_code |= 2;
        return NULL;
    }
    n = ((n + m - 1) / m) * m;
    loc = (char *)calloc((unsigned)((n + 2 * m + 255) / 256), 256);
    if (loc) {
        *t = (struct area_pointers *)(loc + n);
        (*t)->first = loc;
        (*t)->next  = *s;
        *s = *t;
    } else {
        gb_trouble_code |= 1;
    }
    return loc;
}

void gb_free(Area s)
{
    Area t;
    while (*s) {
        *t = (*s)->next;
        free((*s)->first);
        *s = *t;
    }
}

/* ── Graph creation ────────────────────────────────────────────────── */

#define arcs_per_block 102

static Arc *reserve_arcs(long count)
{
    Arc *result;
    if (cur_graph == &dummy_graph || cur_graph == NULL) {
        gb_trouble_code |= 2;
        return NULL;
    }
    if (!next_arc || bad_arc - next_arc < count) {
        next_arc = gb_typed_alloc(arcs_per_block, Arc, cur_graph->data);
        if (!next_arc) {
            bad_arc = NULL;
            return NULL;
        }
        bad_arc = next_arc + arcs_per_block;
    }
    result = next_arc;
    next_arc += count;
    return result;
}

Arc *gb_virgin_arc(void)
{
    Arc *a = reserve_arcs(1);
    return a ? a : dummy_arc;
}

Graph *gb_new_graph(long n)
{
    Graph *g;
    long i;
    gb_trouble_code = 0;
    if (n < 0 || extra_n < 0 || n > LONG_MAX - extra_n ||
        n + extra_n <= 0 ||
        (unsigned long)(n + extra_n) > (unsigned long)LONG_MAX / sizeof(Vertex)) {
        gb_trouble_code = 2;
        return NULL;
    }
    g = calloc(1, sizeof *g);
    if (!g) { gb_trouble_code = 1; return NULL; }
    g->vertices = gb_typed_alloc(n + extra_n, Vertex, g->data);
    if (!g->vertices) { free(g); return NULL; }
    g->n = n;
    for (i = 0; i < n + extra_n; ++i)
        g->vertices[i].name = null_string;
    snprintf(g->id, sizeof g->id, "gb_new_graph(%ld)", n);
    strcpy(g->util_types, "ZZZZZZZZZZZZZZ");
    switch_to_graph(g);
    return g;
}

void gb_new_arc(Vertex *u, Vertex *v, long len)
{
    register Arc *cur_arc = reserve_arcs(1);
    if (!cur_arc) return;
    cur_arc->tip  = v;
    cur_arc->next = u->arcs;
    cur_arc->len  = len;
    u->arcs = cur_arc;
    cur_graph->m++;
}

void gb_new_edge(Vertex *u, Vertex *v, long len)
{
    register Arc *cur_arc = reserve_arcs(2);
    if (!cur_arc) return;
    if (u == v) {
        cur_arc->tip = u;
        cur_arc->next = cur_arc + 1;
        (cur_arc+1)->tip = u;
        (cur_arc+1)->next = u->arcs;
        u->arcs = cur_arc;
        cur_arc->len = (cur_arc+1)->len = len;
        cur_graph->m += 2;
        return;
    }
    if (u < v) {
        cur_arc->tip = v;        cur_arc->next = u->arcs;
        (cur_arc+1)->tip = u;    (cur_arc+1)->next = v->arcs;
        u->arcs = cur_arc;       v->arcs = cur_arc + 1;
    } else {
        (cur_arc+1)->tip = v;    (cur_arc+1)->next = u->arcs;
        u->arcs = cur_arc + 1;
        cur_arc->tip = u;        cur_arc->next = v->arcs;
        v->arcs = cur_arc;
    }
    cur_arc->len = (cur_arc+1)->len = len;
    cur_graph->m += 2;
}

#define string_block_size 1016

char *gb_save_string(char *s)
{
    register char *p = s;
    register long len;
    while (*p++) ;
    len = p - s;
    if (cur_graph == &dummy_graph || cur_graph == NULL) {
        gb_trouble_code |= 2;
        return null_string;
    }
    p = next_string;
    if (!p || len > bad_string - p) {
        long size = string_block_size;
        if (len > size) size = len;
        p = gb_alloc(size, cur_graph->data);
        if (p == NULL) return null_string;
        bad_string = p + size;
    }
    while (*s) *p++ = *s++;
    *p++ = '\0';
    next_string = p;
    return p - len;
}

void switch_to_graph(Graph *g)
{
    if (cur_graph != &dummy_graph && cur_graph != NULL) {
        cur_graph->allocator_next_arc = next_arc;
        cur_graph->allocator_end_arc = bad_arc;
        cur_graph->allocator_next_string = next_string;
        cur_graph->allocator_end_string = bad_string;
    }
    cur_graph = g ? g : &dummy_graph;
    next_arc = cur_graph->allocator_next_arc;
    bad_arc = cur_graph->allocator_end_arc;
    next_string = cur_graph->allocator_next_string;
    bad_string = cur_graph->allocator_end_string;
}

void gb_recycle(Graph *g)
{
    if (g && g != &dummy_graph) {
        if (g == cur_graph) switch_to_graph(NULL);
        gb_free(g->data);
        gb_free(g->aux_data);
        free((char *)g);
    }
}

/* Append bounded text without forming an out-of-range pointer. */
static size_t append_id(char *dst, size_t used, const char *src, size_t limit)
{
    size_t n = 0;
    while (n < limit && used < ID_FIELD_SIZE - 1 && src[n]) {
        dst[used++] = src[n++];
    }
    dst[used] = '\0';
    return used;
}

void make_compound_id(Graph *g, char *s1, Graph *gg, char *s2)
{
    char result[ID_FIELD_SIZE] = {0};
    size_t used = append_id(result, 0, s1, ID_FIELD_SIZE - 1);
    size_t tail = strlen(s2), available = ID_FIELD_SIZE - 1 - used;
    if (tail > available) tail = available;
    available -= tail;
    if (strlen(gg->id) > available && available >= 4) {
        used = append_id(result, used, gg->id, available - 4);
        used = append_id(result, used, "...)", 4);
    } else {
        used = append_id(result, used, gg->id, available);
    }
    append_id(result, used, s2, tail);
    memcpy(g->id, result, sizeof result);
}

void make_double_compound_id(Graph *g, char *s1, Graph *gg,
                             char *s2, Graph *ggg, char *s3)
{
    char result[ID_FIELD_SIZE] = {0};
    size_t used = append_id(result, 0, s1, ID_FIELD_SIZE - 1);
    size_t remaining = ID_FIELD_SIZE - 1 - used;
    size_t middle = strlen(s2), tail = strlen(s3);
    size_t first, second, n1 = strlen(gg->id), n2 = strlen(ggg->id);
    if (middle > remaining) middle = remaining;
    remaining -= middle;
    if (tail > remaining) tail = remaining;
    remaining -= tail;
    if (n1 <= remaining && n2 <= remaining - n1) {
        first = n1; second = n2;
    } else {
        first = remaining / 2;
        if (n1 < first) first = n1;
        second = remaining - first;
        if (n2 < second) { second = n2; first = remaining - second; }
    }
    if (n1 > first && first >= 4) {
        used = append_id(result, used, gg->id, first - 4);
        used = append_id(result, used, "...)", 4);
    } else used = append_id(result, used, gg->id, first);
    used = append_id(result, used, s2, middle);
    if (n2 > second && second >= 4) {
        used = append_id(result, used, ggg->id, second - 4);
        used = append_id(result, used, "...)", 4);
    } else used = append_id(result, used, ggg->id, second);
    append_id(result, used, s3, tail);
    memcpy(g->id, result, sizeof result);
}

/* ── Hash table ────────────────────────────────────────────────────── */

#define HASH_MULT  314159
#define HASH_PRIME 516595003

static long gb_hash(char *t)
{
    register long h;
    for (h = 0; *t; t++) {
        h += (h ^ (h >> 1)) + HASH_MULT * (unsigned char)*t;
        while (h >= HASH_PRIME) h -= HASH_PRIME;
    }
    return h;
}

void hash_in(Vertex *v)
{
    Vertex *u = cur_graph->vertices +
                (gb_hash(v->name) % cur_graph->n);
    v->hash_link = u->hash_head;
    u->hash_head = v;
}

Vertex *hash_out(char *s)
{
    Vertex *u = cur_graph->vertices +
                (gb_hash(s) % cur_graph->n);
    for (u = u->hash_head; u; u = u->hash_link)
        if (strcmp(s, u->name) == 0) return u;
    return NULL;
}

void hash_setup(Graph *g)
{
    Graph *save;
    if (g && g->n > 0) {
        register Vertex *v;
        save = cur_graph;
        cur_graph = g;
        for (v = g->vertices; v < g->vertices + g->n; v++)
            v->hash_head = NULL;
        for (v = g->vertices; v < g->vertices + g->n; v++)
            hash_in(v);
        g->util_types[0] = g->util_types[1] = 'V';
        cur_graph = save;
    }
}

Vertex *hash_lookup(char *s, Graph *g)
{
    Graph *save;
    if (g && g->n > 0) {
        register Vertex *v;
        save = cur_graph;
        cur_graph = g;
        v = hash_out(s);
        cur_graph = save;
        return v;
    }
    return NULL;
}

/* ── Initialiser: compute edge_trick ───────────────────────────────── */

#ifdef __GNUC__
__attribute__((constructor))
#endif
static void gb_init_edge_trick(void)
{
    edge_trick = sizeof(Arc) - (sizeof(Arc) & (sizeof(Arc) - 1));
}
