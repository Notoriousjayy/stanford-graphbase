/*
 * gb_dijk.c — Dijkstra's shortest-path algorithm
 *
 * Derived from Donald E. Knuth's gb_dijk.w (© Stanford University 1993).
 * Includes pluggable priority queues: doubly-linked list and 128-bucket.
 */

#include "gb_dijk.h"
#include "gb_graph.h"
#include <stdio.h>

/* ── Queue link macros ─────────────────────────────────────────────── */

#define llink v.V
#define rlink w.V

/* ── Doubly-linked-list priority queue ─────────────────────────────── */

static Vertex head[128];

void init_dlist(long d)
{
    head->llink = head->rlink = head;
    head->dist = d - 1;
}

void enlist(Vertex *v, long d)
{
    register Vertex *t = head->llink;
    v->dist = d;
    while (d < t->dist) t = t->llink;
    v->llink = t;
    (v->rlink = t->rlink)->llink = v;
    t->rlink = v;
}

void reenlist(Vertex *v, long d)
{
    register Vertex *t = v->llink;
    (t->rlink = v->rlink)->llink = v->llink;
    v->dist = d;
    while (d < t->dist) t = t->llink;
    v->llink = t;
    (v->rlink = t->rlink)->llink = v;
    t->rlink = v;
}

Vertex *del_first(void)
{
    Vertex *t = head->rlink;
    if (t == head) return NULL;
    (head->rlink = t->rlink)->llink = head;
    return t;
}

/* ── 128-bucket priority queue ─────────────────────────────────────── */

static long master_key;

void init_128(long d)
{
    register Vertex *u;
    master_key = d;
    for (u = head; u < head + 128; u++)
        u->llink = u->rlink = u;
}

Vertex *del_128(void)
{
    long d;
    register Vertex *u, *t;
    for (d = master_key; d < master_key + 128; d++) {
        u = head + (d & 0x7f);
        t = u->rlink;
        if (t != u) {
            master_key = d;
            (u->rlink = t->rlink)->llink = u;
            return t;
        }
    }
    return NULL;
}

void enq_128(Vertex *v, long d)
{
    register Vertex *u = head + (d & 0x7f);
    v->dist = d;
    (v->llink = u->llink)->rlink = v;
    v->rlink = u;
    u->llink = v;
}

void req_128(Vertex *v, long d)
{
    register Vertex *u = head + (d & 0x7f);
    (v->llink->rlink = v->rlink)->llink = v->llink;
    v->dist = d;
    (v->llink = u->llink)->rlink = v;
    v->rlink = u;
    u->llink = v;
    if (d < master_key) master_key = d;
}

/* ── Function pointers (defaults) ──────────────────────────────────── */

void    (*init_queue)(long d)         = init_dlist;
void    (*enqueue)(Vertex *v, long d) = enlist;
void    (*requeue)(Vertex *v, long d) = reenlist;
Vertex *(*del_min)(void)              = del_first;

/* ── Dijkstra's algorithm ──────────────────────────────────────────── */

static long dummy_hh(Vertex *v) { (void)v; return 0; }

long dijkstra(Vertex *uu, Vertex *vv, Graph *gg, long (*hh)(Vertex *))
{
    register Vertex *t;
    if (!hh) hh = dummy_hh;

    for (t = gg->vertices + gg->n - 1; t >= gg->vertices; t--)
        t->backlink = NULL;
    uu->backlink = uu;
    uu->dist = 0;
    uu->hh_val = (*hh)(uu);
    (*init_queue)(0L);

    t = uu;
    if (verbose) {
        printf("Distances from %s", uu->name);
        if (hh != dummy_hh) printf(" [%ld]", uu->hh_val);
        printf(":\n");
    }
    while (t != vv) {
        { register Arc *a;
          register long d = t->dist - t->hh_val;
          for (a = t->arcs; a; a = a->next) {
              register Vertex *v2 = a->tip;
              if (v2->backlink) {
                  register long dd = d + a->len + v2->hh_val;
                  if (dd < v2->dist) {
                      v2->backlink = t;
                      (*requeue)(v2, dd);
                  }
              } else {
                  v2->hh_val = (*hh)(v2);
                  v2->backlink = t;
                  (*enqueue)(v2, d + a->len + v2->hh_val);
              }
          }
        }
        t = (*del_min)();
        if (t == NULL) return -1;
        if (verbose) {
            printf(" %ld to %s", t->dist - t->hh_val + uu->hh_val, t->name);
            if (hh != dummy_hh) printf(" [%ld]", t->hh_val);
            printf(" via %s\n", t->backlink->name);
        }
    }
    return vv->dist - vv->hh_val + uu->hh_val;
}

void print_dijkstra_result(Vertex *vv)
{
    register Vertex *t, *p, *q;
    t = NULL; p = vv;
    if (!p->backlink) {
        printf("Sorry, %s is unreachable.\n", p->name);
        return;
    }
    do { q = p->backlink; p->backlink = t; t = p; p = q; } while (t != p);
    do { printf("%10ld %s\n", t->dist - t->hh_val + p->hh_val, t->name);
         t = t->backlink; } while (t);
    t = p;
    do { q = t->backlink; t->backlink = p; p = t; t = q; } while (p != vv);
}
