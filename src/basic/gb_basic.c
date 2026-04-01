/*
 * gb_basic.c — Classical graph generators and transformers
 *
 * Derived from Donald E. Knuth's gb_basic.w (© Stanford University 1993).
 * Implements board, complement, gunion, product.
 */

#include "gb_basic.h"
#include "gb_graph.h"
#include <stdio.h>
#include <string.h>

/* ── Private state ─────────────────────────────────────────────────── */

#define MAX_D    91
#define BUF_SIZE 4096

static Area working_storage;
static char buffer[BUF_SIZE];
static long nn[MAX_D + 1];
static long wr[MAX_D + 1];
static long del[MAX_D + 1];
static long sig[MAX_D + 2];
static long xx[MAX_D + 1], yy[MAX_D + 1];

#define basic_panic(c) \
    { panic_code = (c); gb_free(working_storage); \
      gb_trouble_code = 0; return NULL; }

#define vert_offset(v, delta) ((Vertex *)(((siz_t)(v)) + (delta)))
#define tmp  u.V
#define tlen z.A

/* ════════════════════════════════════════════════════════════════════
 *  board — generalised chessboard graph
 * ════════════════════════════════════════════════════════════════════ */

Graph *board(long n1, long n2, long n3, long n4,
             long piece, long wrap, long directed)
{
    Graph *new_graph;
    register long j, k, d;
    register Vertex *v;
    long n, p, l;

    /* Normalise */
    if (piece == 0) piece = 1;
    if (n1 <= 0) { n1 = n2 = 8; n3 = 0; }
    nn[1] = n1;
    if (n2 <= 0) { k = 2; d = -n2; n3 = n4 = 0; }
    else {
        nn[2] = n2;
        if (n3 <= 0) { k = 3; d = -n3; n4 = 0; }
        else {
            nn[3] = n3;
            if (n4 <= 0) { k = 4; d = -n4; }
            else { nn[4] = n4; d = 4; goto b_done; }
        }
    }
    if (d == 0) { d = k - 1; goto b_done; }
    if (d > MAX_D) basic_panic(bad_specs);
    for (j = 1; k <= d; j++, k++) nn[k] = nn[j];
b_done:

    /* Set up graph */
    {
        float nnn;
        for (n = 1, nnn = 1.0, j = 1; j <= d; j++) {
            nnn *= (float)nn[j];
            if (nnn > 1000000000.0) basic_panic(very_bad_specs);
            n *= nn[j];
        }
        new_graph = gb_new_graph(n);
        if (new_graph == NULL) basic_panic(no_room);
        sprintf(new_graph->id, "board(%ld,%ld,%ld,%ld,%ld,%ld,%d)",
                n1, n2, n3, n4, piece, wrap, directed ? 1 : 0);
        strcpy(new_graph->util_types, "ZZZIIIZZZZZZZZ");

        /* Name vertices */
        nn[0] = xx[0] = xx[1] = xx[2] = xx[3] = 0;
        for (k = 4; k <= d; k++) xx[k] = 0;
        for (v = new_graph->vertices; ; v++) {
            char *q = buffer;
            for (k = 1; k <= d; k++) {
                sprintf(q, ".%ld", xx[k]);
                while (*q) q++;
            }
            v->name = gb_save_string(&buffer[1]);
            v->x.I = xx[1]; v->y.I = xx[2]; v->z.I = xx[3];
            for (k = d; xx[k] + 1 == nn[k]; k--) xx[k] = 0;
            if (k == 0) break;
            xx[k]++;
        }
    }

    /* Insert arcs */
    {
        long w = wrap;
        for (k = 1; k <= d; k++, w >>= 1) {
            wr[k] = w & 1;
            del[k] = sig[k] = 0;
        }
        sig[0] = del[0] = sig[d+1] = 0;
    }
    p = piece; if (p < 0) p = -p;

    while (1) {
        for (k = d; sig[k]+(del[k]+1)*(del[k]+1) > p; k--) del[k] = 0;
        if (k == 0) break;
        del[k]++;
        sig[k+1] = sig[k] + del[k]*del[k];
        for (k++; k <= d; k++) sig[k+1] = sig[k];
        if (sig[d+1] < p) continue;

        while (1) {
            for (k = 1; k <= d; k++) xx[k] = 0;
            for (v = new_graph->vertices; ; v++) {
                for (k = 1; k <= d; k++) yy[k] = xx[k] + del[k];
                for (l = 1; ; l++) {
                    int off = 0;
                    for (k = 1; k <= d; k++) {
                        if (yy[k] < 0) {
                            if (!wr[k]) { off = 1; break; }
                            do yy[k] += nn[k]; while (yy[k] < 0);
                        } else if (yy[k] >= nn[k]) {
                            if (!wr[k]) { off = 1; break; }
                            do yy[k] -= nn[k]; while (yy[k] >= nn[k]);
                        }
                    }
                    if (off) break;
                    if (piece < 0) {
                        int eq = 1;
                        for (k = 1; k <= d; k++)
                            if (yy[k] != xx[k]) { eq = 0; break; }
                        if (eq) break;
                    }
                    for (k = 2, j = yy[1]; k <= d; k++)
                        j = nn[k] * j + yy[k];
                    if (directed) gb_new_arc(v, new_graph->vertices+j, l);
                    else gb_new_edge(v, new_graph->vertices+j, l);
                    if (piece > 0) break;
                    for (k = 1; k <= d; k++) yy[k] += del[k];
                }
                for (k = d; xx[k]+1 == nn[k]; k--) xx[k] = 0;
                if (k == 0) break;
                xx[k]++;
            }
            for (k = d; del[k] <= 0; k--) del[k] = -del[k];
            if (sig[k] == 0) break;
            del[k] = -del[k];
        }
    }

    if (gb_trouble_code) { gb_recycle(new_graph); basic_panic(alloc_fault); }
    return new_graph;
}

/* ════════════════════════════════════════════════════════════════════
 *  complement — complement (or copy) of a graph
 * ════════════════════════════════════════════════════════════════════ */

Graph *complement(Graph *g, long copy, long self, long directed)
{
    Graph *new_graph;
    register long n;
    register Vertex *v, *u;
    register siz_t delta;

    if (g == NULL) { panic_code = missing_operand; return NULL; }
    n = g->n;
    new_graph = gb_new_graph(n);
    if (new_graph == NULL) { panic_code = no_room; return NULL; }
    delta = ((siz_t)(new_graph->vertices)) - ((siz_t)(g->vertices));
    for (u = new_graph->vertices, v = g->vertices;
         v < g->vertices + n; u++, v++)
        u->name = gb_save_string(v->name);

    sprintf(buffer, ",%d,%d,%d)", copy?1:0, self?1:0, directed?1:0);
    make_compound_id(new_graph, "complement(", g, buffer);

    for (v = g->vertices; v < g->vertices + n; v++) {
        register Vertex *vv;
        u = vert_offset(v, delta);
        { register Arc *a;
          for (a = v->arcs; a; a = a->next)
              vert_offset(a->tip, delta)->tmp = u;
        }
        if (directed) {
            for (vv = new_graph->vertices;
                 vv < new_graph->vertices + n; vv++)
                if ((vv->tmp == u && copy) || (vv->tmp != u && !copy))
                    if (vv != u || self) gb_new_arc(u, vv, 1L);
        } else {
            for (vv = (self ? u : u + 1);
                 vv < new_graph->vertices + n; vv++)
                if ((vv->tmp == u && copy) || (vv->tmp != u && !copy))
                    gb_new_edge(u, vv, 1L);
        }
    }
    for (v = new_graph->vertices; v < new_graph->vertices + n; v++)
        v->tmp = NULL;

    if (gb_trouble_code) {
        gb_recycle(new_graph); panic_code = alloc_fault;
        gb_trouble_code = 0; return NULL;
    }
    return new_graph;
}

/* ════════════════════════════════════════════════════════════════════
 *  gunion — union of two graphs
 * ════════════════════════════════════════════════════════════════════ */

Graph *gunion(Graph *g, Graph *gg, long multi, long directed)
{
    Graph *new_graph;
    register long n;
    register Vertex *v, *u;
    register siz_t delta, ddelta;

    if (g == NULL || gg == NULL) { panic_code = missing_operand; return NULL; }
    n = g->n;
    new_graph = gb_new_graph(n);
    if (new_graph == NULL) { panic_code = no_room; return NULL; }
    delta  = ((siz_t)(new_graph->vertices)) - ((siz_t)(g->vertices));
    ddelta = ((siz_t)(new_graph->vertices)) - ((siz_t)(gg->vertices));
    for (u = new_graph->vertices, v = g->vertices;
         v < g->vertices + n; u++, v++)
        u->name = gb_save_string(v->name);

    sprintf(buffer, ",%d,%d)", multi?1:0, directed?1:0);
    make_double_compound_id(new_graph, "gunion(", g, ",", gg, buffer);

    for (v = g->vertices; v < g->vertices + n; v++) {
        register Arc *a;
        register Vertex *vv  = vert_offset(v, delta);
        register Vertex *vvv = vert_offset(vv, -ddelta);

        for (a = v->arcs; a; a = a->next) {
            u = vert_offset(a->tip, delta);
            if (directed) {
                if (multi || u->tmp != vv) gb_new_arc(vv, u, a->len);
                else { Arc *b = u->tlen; if (a->len < b->len) b->len = a->len; }
                u->tmp = vv; u->tlen = vv->arcs;
            } else if (u >= vv) {
                if (multi || u->tmp != vv) gb_new_edge(vv, u, a->len);
                else { Arc *b = u->tlen; if (a->len < b->len) b->len = (b+1)->len = a->len; }
                u->tmp = vv; u->tlen = vv->arcs;
                if (u == vv && a->next == a + 1) a++;
            }
        }
        if (vvv < gg->vertices + gg->n)
            for (a = vvv->arcs; a; a = a->next) {
                u = vert_offset(a->tip, ddelta);
                if (u < new_graph->vertices + n) {
                    if (directed) {
                        if (multi || u->tmp != vv) gb_new_arc(vv, u, a->len);
                        else { Arc *b = u->tlen; if (a->len < b->len) b->len = a->len; }
                        u->tmp = vv; u->tlen = vv->arcs;
                    } else if (u >= vv) {
                        if (multi || u->tmp != vv) gb_new_edge(vv, u, a->len);
                        else { Arc *b = u->tlen; if (a->len < b->len) b->len = (b+1)->len = a->len; }
                        u->tmp = vv; u->tlen = vv->arcs;
                        if (u == vv && a->next == a + 1) a++;
                    }
                }
            }
    }
    for (v = new_graph->vertices; v < new_graph->vertices + n; v++)
        v->tmp = NULL, v->tlen = NULL;

    if (gb_trouble_code) {
        gb_recycle(new_graph); panic_code = alloc_fault;
        gb_trouble_code = 0; return NULL;
    }
    return new_graph;
}

/* ════════════════════════════════════════════════════════════════════
 *  product — cartesian / direct / strong product
 * ════════════════════════════════════════════════════════════════════ */

Graph *product(Graph *g, Graph *gg, long type, long directed)
{
    Graph *new_graph;
    register Vertex *v, *u, *vv;
    register long n;

    if (g == NULL || gg == NULL) { panic_code = missing_operand; return NULL; }
    {
        float tp = ((float)(g->n)) * ((float)(gg->n));
        if (tp > 1000000000.0) { panic_code = very_bad_specs; return NULL; }
    }
    n = (g->n) * (gg->n);
    new_graph = gb_new_graph(n);
    if (new_graph == NULL) { panic_code = no_room; return NULL; }

    for (u = new_graph->vertices, v = g->vertices, vv = gg->vertices;
         u < new_graph->vertices + n; u++) {
        sprintf(buffer, "%.*s,%.*s",
                BUF_SIZE/2-1, v->name, (BUF_SIZE-1)/2, vv->name);
        u->name = gb_save_string(buffer);
        if (++vv == gg->vertices + gg->n) { vv = gg->vertices; v++; }
    }
    sprintf(buffer, ",%d,%d)", (type?2:0)-(int)(type&1), directed?1:0);
    make_double_compound_id(new_graph, "product(", g, ",", gg, buffer);

    /* Cartesian arcs */
    if ((type & 1) == 0) {
        register Vertex *uu, *uuu;
        register Arc *a;
        register siz_t delta =
            ((siz_t)(new_graph->vertices)) - ((siz_t)(gg->vertices));
        for (u = gg->vertices; u < gg->vertices + gg->n; u++)
            for (a = u->arcs; a; a = a->next) {
                v = a->tip;
                if (!directed) {
                    if (u > v) continue;
                    if (u == v && a->next == a+1) a++;
                }
                for (uu = vert_offset(u, delta), vv = vert_offset(v, delta);
                     uu < new_graph->vertices + n;
                     uu += gg->n, vv += gg->n)
                    if (directed) gb_new_arc(uu, vv, a->len);
                    else gb_new_edge(uu, vv, a->len);
            }
        for (u = g->vertices, uu = new_graph->vertices;
             uu < new_graph->vertices + n;
             u++, uu += gg->n)
            for (a = u->arcs; a; a = a->next) {
                v = a->tip;
                if (!directed) {
                    if (u > v) continue;
                    if (u == v && a->next == a+1) a++;
                }
                vv = new_graph->vertices + ((gg->n)*(v - g->vertices));
                for (uuu = uu; uuu < uu + gg->n; uuu++, vv++)
                    if (directed) gb_new_arc(uuu, vv, a->len);
                    else gb_new_edge(uuu, vv, a->len);
            }
    }

    /* Direct product arcs */
    if (type) {
        Vertex *uu; Arc *a;
        siz_t delta0 = ((siz_t)(new_graph->vertices)) -
                         ((siz_t)(gg->vertices));
        siz_t dl = (gg->n) * sizeof(Vertex);
        register siz_t delta, ddelta;
        for (uu = g->vertices, delta = delta0;
             uu < g->vertices + g->n; uu++, delta += dl)
            for (a = uu->arcs; a; a = a->next) {
                vv = a->tip;
                if (!directed) {
                    if (uu > vv) continue;
                    if (uu == vv && a->next == a+1) a++;
                }
                ddelta = delta0 + dl * (vv - g->vertices);
                for (u = gg->vertices; u < gg->vertices + gg->n; u++) {
                    register Arc *aa;
                    for (aa = u->arcs; aa; aa = aa->next) {
                        long length = a->len;
                        if (length > aa->len) length = aa->len;
                        v = aa->tip;
                        if (directed)
                            gb_new_arc(vert_offset(u, delta),
                                       vert_offset(v, ddelta), length);
                        else
                            gb_new_edge(vert_offset(u, delta),
                                        vert_offset(v, ddelta), length);
                    }
                }
            }
    }

    if (gb_trouble_code) {
        gb_recycle(new_graph); panic_code = alloc_fault;
        gb_trouble_code = 0; return NULL;
    }
    return new_graph;
}
