/*
 * gb_rand.c — Random graph generators
 *
 * Derived from Donald E. Knuth's gb_rand.w (© Stanford University 1993).
 * Uses Walker's alias method for non-uniform distributions.
 */

#include "gb_rand.h"
#include "gb_graph.h"
#include "gb_flip.h"
#include <stdio.h>
#include <string.h>

/* ── Private types ─────────────────────────────────────────────────── */

typedef struct {
    long prob;
    long inx;
} magic_entry;

typedef struct rand_node_struct {
    long key;
    struct rand_node_struct *link;
    long j;
} rand_node;

/* ── Private state ─────────────────────────────────────────────────── */

static Area   temp_nodes;
static char   name_buf[24];

#define rand_len \
    (min_len == max_len ? min_len : min_len + gb_unif_rand(max_len - min_len + 1))
#define dist_code(x) ((x) ? "dist" : "0")
#define panic(c) { panic_code = (c); gb_trouble_code = 0; return NULL; }

/* ── Walker alias table construction ───────────────────────────────── */

static magic_entry *walker(long n, long nn, long *dist, Graph *g)
{
    magic_entry *table;
    long t;
    rand_node *hi = NULL, *lo = NULL;
    register rand_node *p, *q;
    rand_node *base = gb_typed_alloc(nn, rand_node, temp_nodes);
    table = gb_typed_alloc(nn, magic_entry, g->aux_data);
    if (!gb_trouble_code) {
        t = 0x40000000 / nn;
        p = base;
        while (nn > n) {
            p->key = 0; p->link = lo; p->j = --nn; lo = p++;
        }
        for (dist = dist + n - 1; n > 0; dist--, p++) {
            p->key = *dist; p->j = --n;
            if (*dist > t) p->link = hi, hi = p;
            else p->link = lo, lo = p;
        }
        while (hi) {
            register magic_entry *r; register long x;
            p = hi; hi = p->link;
            q = lo; lo = q->link;
            r = table + q->j;
            x = t * q->j + q->key - 1;
            r->prob = x + x + 1;
            r->inx = p->j;
            if ((p->key -= t - q->key) > t) p->link = hi, hi = p;
            else p->link = lo, lo = p;
        }
        while (lo) {
            register magic_entry *r; register long x;
            q = lo; lo = q->link;
            r = table + q->j;
            x = t * q->j + t - 1;
            r->prob = x + x + 1;
        }
    }
    gb_free(temp_nodes);
    return table;
}

/* ════════════════════════════════════════════════════════════════════ */

Graph *random_graph(unsigned long n, unsigned long m,
    long multi, long self, long directed,
    long *dist_from, long *dist_to,
    long min_len, long max_len, long seed)
{
    Graph *new_graph;
    long mm;
    register long k;
    long nn = 1, kk = 31;
    magic_entry *from_table = NULL, *to_table = NULL;

    if (n == 0) panic(bad_specs);
    if (min_len > max_len) panic(very_bad_specs);
    if (((unsigned long)(max_len))-((unsigned long)(min_len)) >=
        ((unsigned long)0x80000000)) panic(bad_specs+1);

    /* Check distributions */
    if (dist_from) {
        register long acc, *p;
        for (acc = 0, p = dist_from; p < dist_from + n; p++) {
            if (*p < 0) panic(invalid_operand);
            if (*p > 0x40000000 - acc) panic(invalid_operand+1);
            acc += *p;
        }
        if (acc != 0x40000000) panic(invalid_operand+2);
    }
    if (dist_to) {
        register long acc, *p;
        for (acc = 0, p = dist_to; p < dist_to + n; p++) {
            if (*p < 0) panic(invalid_operand+5);
            if (*p > 0x40000000 - acc) panic(invalid_operand+6);
            acc += *p;
        }
        if (acc != 0x40000000) panic(invalid_operand+7);
    }

    gb_init_rand(seed);

    new_graph = gb_new_graph(n);
    if (new_graph == NULL) panic(no_room);
    for (k = 0; k < (long)n; k++) {
        sprintf(name_buf, "%ld", k);
        (new_graph->vertices + k)->name = gb_save_string(name_buf);
    }
    sprintf(new_graph->id, "random_graph(%lu,%lu,%d,%d,%d,%s,%s,%ld,%ld,%ld)",
        n, m, multi>0?1:multi<0?-1:0, self?1:0, directed?1:0,
        dist_code(dist_from), dist_code(dist_to), min_len, max_len, seed);

    if (dist_from) {
        while (nn < (long)n) nn += nn, kk--;
        from_table = walker(n, nn, dist_from, new_graph);
    }
    if (dist_to) {
        while (nn < (long)n) nn += nn, kk--;
        to_table = walker(n, nn, dist_to, new_graph);
    }
    if (gb_trouble_code) {
        gb_recycle(new_graph); panic(alloc_fault);
    }

    for (mm = m; mm; mm--) {
        register Vertex *u, *v;
    repeat:
        if (dist_from) {
            long uu = gb_next_rand(); k = uu >> kk;
            magic_entry *mg = from_table + k;
            u = new_graph->vertices + (uu <= mg->prob ? k : mg->inx);
        } else u = new_graph->vertices + gb_unif_rand(n);
        if (dist_to) {
            long uu = gb_next_rand(); k = uu >> kk;
            magic_entry *mg = to_table + k;
            v = new_graph->vertices + (uu <= mg->prob ? k : mg->inx);
        } else v = new_graph->vertices + gb_unif_rand(n);
        if (u == v && !self) goto repeat;
        if (multi <= 0) {
            if (gb_trouble_code) goto trouble;
            { register Arc *a;
              for (a = u->arcs; a; a = a->next)
                  if (a->tip == v) {
                      if (multi == 0) goto repeat;
                      else { long len2 = rand_len;
                             if (len2 < a->len) { a->len = len2;
                                 if (!directed) {
                                     if (u <= v) (a+1)->len = len2;
                                     else (a-1)->len = len2;
                                 }
                             }
                             goto done;
                      }
                  }
            }
        }
        if (directed) gb_new_arc(u, v, rand_len);
        else gb_new_edge(u, v, rand_len);
    done:;
    }
trouble:
    if (gb_trouble_code) { gb_recycle(new_graph); panic(alloc_fault); }
    gb_free(new_graph->aux_data);
    return new_graph;
}

/* ════════════════════════════════════════════════════════════════════ */

Graph *random_bigraph(unsigned long n1, unsigned long n2,
    unsigned long m, long multi,
    long *dist1, long *dist2,
    long min_len, long max_len, long seed)
{
    unsigned long n = n1 + n2;
    Area new_dists;
    long *df, *dt;
    Graph *new_graph;
    init_area(new_dists);

    if (n1 == 0 || n2 == 0) panic(bad_specs);
    if (min_len > max_len) panic(very_bad_specs);
    if (((unsigned long)(max_len))-((unsigned long)(min_len)) >=
        ((unsigned long)0x80000000)) panic(bad_specs+1);

    df = gb_typed_alloc(n, long, new_dists);
    dt = gb_typed_alloc(n, long, new_dists);
    if (gb_trouble_code) { gb_free(new_dists); panic(no_room+2); }

    { register long *p, *q; register long k2;
      p = dist1; q = df;
      if (p) while (p < dist1+n1) *q++ = *p++;
      else for (k2 = 0; k2 < (long)n1; k2++) *q++ = (0x40000000+k2)/n1;
      p = dist2; q = dt+n1;
      if (p) while (p < dist2+n2) *q++ = *p++;
      else for (k2 = 0; k2 < (long)n2; k2++) *q++ = (0x40000000+k2)/n2;
    }

    new_graph = random_graph(n, m, multi, 0L, 0L, df, dt, min_len, max_len, seed);
    if (new_graph) {
        sprintf(new_graph->id, "random_bigraph(%lu,%lu,%lu,%d,%s,%s,%ld,%ld,%ld)",
            n1, n2, m, multi>0?1:multi<0?-1:0,
            dist_code(dist1), dist_code(dist2), min_len, max_len, seed);
        mark_bipartite(new_graph, n1);
    }
    gb_free(new_dists);
    return new_graph;
}

/* ════════════════════════════════════════════════════════════════════ */

long random_lengths(Graph *g, long directed,
                    long min_len, long max_len, long *dist, long seed)
{
    register Vertex *u, *v;
    register Arc *a;
    long nn2 = 1, kk = 31;
    magic_entry *dist_table = NULL;
    static char buf[] = "1,-1000000001,-1000000000,dist,1000000000)";

    if (g == NULL) return missing_operand;
    gb_init_rand(seed);
    if (min_len > max_len) return very_bad_specs;
    if (((unsigned long)(max_len))-((unsigned long)(min_len)) >=
        ((unsigned long)0x80000000)) return bad_specs;

    if (dist) {
        register long acc, *p; long nv = max_len - min_len + 1;
        for (acc = 0, p = dist; p < dist + nv; p++) {
            if (*p < 0) return -1;
            if (*p > 0x40000000 - acc) return 1;
            acc += *p;
        }
        if (acc != 0x40000000) return 2;
        while (nn2 < nv) nn2 += nn2, kk--;
        dist_table = walker(nv, nn2, dist, g);
        if (gb_trouble_code) { gb_trouble_code = 0; return alloc_fault; }
    }

    sprintf(buf, ",%d,%ld,%ld,%s,%ld)", directed?1:0,
            min_len, max_len, dist_code(dist), seed);
    make_compound_id(g, "random_lengths(", g, buf);

    for (u = g->vertices; u < g->vertices + g->n; u++)
        for (a = u->arcs; a; a = a->next) {
            v = a->tip;
            if (directed == 0 && u > v) a->len = (a-1)->len;
            else {
                long len2;
                if (dist == 0) len2 = rand_len;
                else {
                    long uu = gb_next_rand(); long k2 = uu >> kk;
                    magic_entry *mg = dist_table + k2;
                    len2 = (uu <= mg->prob) ? min_len + k2 : min_len + mg->inx;
                }
                a->len = len2;
                if (directed == 0 && u == v && a->next == a + 1)
                    (++a)->len = len2;
            }
        }
    return 0;
}
