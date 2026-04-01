/*
 * gb_graph.c — Core data structures for the Stanford GraphBase
 *
 * Derived from Donald E. Knuth's gb_graph.w (© Stanford University 1993).
 */

#include "gb_graph.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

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

Arc *gb_virgin_arc(void)
{
    register Arc *cur_arc = next_arc;
    if (cur_arc == bad_arc) {
        cur_arc = gb_typed_alloc(arcs_per_block, Arc, cur_graph->data);
        if (cur_arc == NULL)
            cur_arc = dummy_arc;
        else {
            next_arc = cur_arc + 1;
            bad_arc  = cur_arc + arcs_per_block;
        }
    } else {
        next_arc++;
    }
    return cur_arc;
}

Graph *gb_new_graph(long n)
{
    cur_graph = (Graph *)calloc(1, sizeof(Graph));
    if (cur_graph) {
        cur_graph->vertices = gb_typed_alloc(n + extra_n, Vertex,
                                             cur_graph->data);
        if (cur_graph->vertices) {
            Vertex *p;
            cur_graph->n = n;
            for (p = cur_graph->vertices + n + extra_n - 1;
                 p >= cur_graph->vertices; p--)
                p->name = null_string;
            sprintf(cur_graph->id, "gb_new_graph(%ld)", n);
            strcpy(cur_graph->util_types, "ZZZZZZZZZZZZZZ");
        } else {
            free((char *)cur_graph);
            cur_graph = NULL;
        }
    }
    next_arc = bad_arc = NULL;
    next_string = bad_string = NULL;
    gb_trouble_code = 0;
    return cur_graph;
}

void gb_new_arc(Vertex *u, Vertex *v, long len)
{
    register Arc *cur_arc = gb_virgin_arc();
    cur_arc->tip  = v;
    cur_arc->next = u->arcs;
    cur_arc->len  = len;
    u->arcs = cur_arc;
    cur_graph->m++;
}

void gb_new_edge(Vertex *u, Vertex *v, long len)
{
    register Arc *cur_arc = gb_virgin_arc();
    if (cur_arc != dummy_arc) next_arc++;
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
    p = next_string;
    if (p + len > bad_string) {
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
    cur_graph->ww.A = next_arc;    cur_graph->xx.A = bad_arc;
    cur_graph->yy.S = next_string; cur_graph->zz.S = bad_string;
    cur_graph = (g ? g : &dummy_graph);
    next_arc    = cur_graph->ww.A; bad_arc    = cur_graph->xx.A;
    next_string = cur_graph->yy.S; bad_string = cur_graph->zz.S;
    cur_graph->ww.A = NULL;  cur_graph->xx.A = NULL;
    cur_graph->yy.S = NULL;  cur_graph->zz.S = NULL;
}

void gb_recycle(Graph *g)
{
    if (g) {
        gb_free(g->data);
        gb_free(g->aux_data);
        free((char *)g);
    }
}

void make_compound_id(Graph *g, char *s1, Graph *gg, char *s2)
{
    int avail = ID_FIELD_SIZE - (int)strlen(s1) - (int)strlen(s2);
    char tmp[ID_FIELD_SIZE];
    strcpy(tmp, gg->id);
    if ((int)strlen(tmp) < avail)
        sprintf(g->id, "%s%s%s", s1, tmp, s2);
    else
        sprintf(g->id, "%s%.*s...)%s", s1, avail - 5, tmp, s2);
}

void make_double_compound_id(Graph *g, char *s1, Graph *gg,
                             char *s2, Graph *ggg, char *s3)
{
    int avail = ID_FIELD_SIZE - (int)strlen(s1) -
                (int)strlen(s2) - (int)strlen(s3);
    if ((int)strlen(gg->id) + (int)strlen(ggg->id) < avail)
        sprintf(g->id, "%s%s%s%s%s", s1, gg->id, s2, ggg->id, s3);
    else
        sprintf(g->id, "%s%.*s...)%s%.*s...)%s",
                s1, avail/2 - 5, gg->id, s2, (avail-9)/2, ggg->id, s3);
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
