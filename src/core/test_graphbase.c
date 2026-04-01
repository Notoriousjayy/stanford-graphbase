/*
 * test_graphbase.c — Comprehensive test suite for the Stanford GraphBase
 *
 * Compile:  make test
 */

#include "gb_graph.h"
#include "gb_io.h"
#include "gb_flip.h"
#include "gb_sort.h"
#include "gb_basic.h"
#include "gb_rand.h"
#include "gb_dijk.h"
#include "gb_save.h"
#include <assert.h>

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name, cond) do { \
    if (cond) { tests_passed++; } \
    else { tests_failed++; \
           fprintf(stderr, "FAIL: %s (line %d)\n", name, __LINE__); } \
} while(0)

/* ── gb_flip ── */
static void test_flip(void)
{
    long j;
    gb_init_rand(-314159L);
    TEST("flip: first value", gb_next_rand() == 119318998L);
    for (j = 1; j <= 133; j++) gb_next_rand();
    TEST("flip: unif_rand", gb_unif_rand(0x55555555L) == 748103812L);
    printf("  gb_flip ............ OK\n");
}

/* ── gb_graph ── */
static void test_graph_core(void)
{
    Graph *g; Vertex *u, *v; Area s; init_area(s);
    TEST("alloc: zero fails", gb_alloc(0L, s) == NULL);
    TEST("alloc: trouble", gb_trouble_code == 2);
    gb_trouble_code = 0;
    g = gb_new_graph(2L);
    TEST("new_graph: ok", g != NULL && g->n == 2);
    u = g->vertices; v = u + 1;
    u->name = gb_save_string("vertex 0");
    v->name = gb_save_string("vertex 1");
    TEST("save_string", strncmp(u->name, v->name, 7) == 0);
    gb_new_edge(v, u, -1L);
    gb_new_edge(u, u, 1L);
    gb_new_arc(v, u, -1L);
    TEST("arc count", g->m == 5);
    gb_recycle(g); gb_free(s);
    printf("  gb_graph ........... OK\n");
}

/* ── Hash table ── */
static void test_hash(void)
{
    Graph *g = gb_new_graph(5L); Vertex *v; long i; char buf[16];
    for (i = 0; i < 5; i++) {
        sprintf(buf, "node_%ld", i);
        (g->vertices + i)->name = gb_save_string(buf);
    }
    hash_setup(g);
    v = hash_lookup("node_3", g);
    TEST("hash: found", v != NULL && v == g->vertices + 3);
    TEST("hash: miss", hash_lookup("nope", g) == NULL);
    gb_recycle(g);
    printf("  hash table ......... OK\n");
}

/* ── gb_sort ── */
typedef struct { long key; struct test_node *link; long data; } test_node;

static void test_sort(void)
{
    test_node nodes[10]; long i, prev; int ok = 1;
    gb_init_rand(42);
    for (i = 0; i < 10; i++) {
        nodes[i].key = (9 - i) * 100;
        nodes[i].link = (i < 9) ? (struct test_node *)&nodes[i+1] : NULL;
    }
    gb_linksort(&nodes[0]);
    prev = 0x7fffffffL;
    for (i = 127; i >= 0; i--) {
        test_node *p;
        for (p = (test_node *)gb_sorted[i]; p; p = (test_node *)p->link)
            if (p->key > prev) { ok = 0; break; } else prev = p->key;
    }
    TEST("sort: order", ok);
    printf("  gb_sort ............ OK\n");
}

/* ── gb_basic: board ── */
static void test_board(void)
{
    Graph *g;
    g = complete(5);
    TEST("K5: n=5 m=20", g && g->n == 5 && g->m == 20);
    gb_recycle(g);
    g = board(8L,8L,0L,0L,1L,0L,0L);
    TEST("8x8 wazir: 64", g && g->n == 64);
    gb_recycle(g);
    g = circuit(6);
    TEST("C6: m=12", g && g->m == 12);
    gb_recycle(g);
    g = empty(10);
    TEST("E10: m=0", g && g->m == 0);
    gb_recycle(g);
    printf("  board .............. OK\n");
}

/* ── complement ── */
static void test_complement(void)
{
    Graph *g = circuit(5), *gc = complement(g,0,0,0);
    TEST("comp C5: m=10", gc && gc->m == 10);
    gb_recycle(gc); gb_recycle(g);
    g = complete(4); gc = complement(g,1,0,0);
    TEST("copy K4: m=12", gc && gc->m == 12);
    gb_recycle(gc); gb_recycle(g);
    printf("  complement ......... OK\n");
}

/* ── product ── */
static void test_product(void)
{
    Graph *g1 = circuit(3), *g2 = circuit(4);
    Graph *gp = product(g1, g2, cartesian, 0);
    TEST("C3×C4: n=12 m=48", gp && gp->n == 12 && gp->m == 48);
    gb_recycle(gp); gb_recycle(g2); gb_recycle(g1);
    printf("  product ............ OK\n");
}

/* ── gunion ── */
static void test_gunion(void)
{
    Graph *g1 = circuit(4), *g2 = circuit(4);
    Graph *gu = gunion(g1, g2, 0, 0);
    TEST("union: m=8", gu && gu->m == 8);
    gb_recycle(gu); gb_recycle(g2); gb_recycle(g1);
    printf("  gunion ............. OK\n");
}

/* ── gb_rand ── */
static void test_rand(void)
{
    Graph *g;
    g = random_graph(100,200,0,0,0,NULL,NULL,1,1,0);
    TEST("rand: n=100 m=400", g && g->n == 100 && g->m == 400);
    gb_recycle(g);
    g = random_graph(50,100,1,1,1,NULL,NULL,0,10,42);
    TEST("rand dir: m=100", g && g->m == 100);
    gb_recycle(g);
    g = random_bigraph(10,15,30,0,NULL,NULL,1,1,7);
    TEST("bigraph: n=25 m=60", g && g->n == 25 && g->m == 60);
    gb_recycle(g);
    printf("  gb_rand ............ OK\n");
}

/* ── gb_dijk ── */
static void test_dijkstra(void)
{
    Graph *g = gb_new_graph(4); long i, d; char buf[8];
    for (i = 0; i < 4; i++) {
        sprintf(buf, "%ld", i);
        (g->vertices+i)->name = gb_save_string(buf);
    }
    gb_new_arc(g->vertices+0, g->vertices+1, 5L);
    gb_new_arc(g->vertices+1, g->vertices+2, 5L);
    gb_new_arc(g->vertices+2, g->vertices+3, 5L);
    gb_new_arc(g->vertices+0, g->vertices+3, 20L);
    d = dijkstra(g->vertices, g->vertices+3, g, NULL);
    TEST("dijk: dist=15", d == 15);
    gb_recycle(g);

    g = gb_new_graph(3);
    for (i = 0; i < 3; i++) {
        sprintf(buf, "%ld", i);
        (g->vertices+i)->name = gb_save_string(buf);
    }
    gb_new_arc(g->vertices, g->vertices+1, 1L);
    d = dijkstra(g->vertices, g->vertices+2, g, NULL);
    TEST("dijk: unreach=-1", d == -1);
    gb_recycle(g);
    printf("  gb_dijk ............ OK\n");
}

/* ── gb_save ── */
static void test_save_restore(void)
{
    Graph *g = complete(4), *g2; long rc;
    rc = save_graph(g, "/tmp/test_sgb.dat");
    TEST("save: rc=0", rc == 0);
    g2 = restore_graph("/tmp/test_sgb.dat");
    TEST("restore: ok", g2 != NULL);
    if (g2) {
        TEST("restore: n", g2->n == g->n);
        TEST("restore: m", g2->m == g->m);
        TEST("restore: name", strcmp(g2->vertices->name, g->vertices->name)==0);
        gb_recycle(g2);
    }
    gb_recycle(g);
    printf("  gb_save ............ OK\n");
}

/* ── Integration ── */
static void test_integration(void)
{
    Graph *g = board(4L,4L,4L,0L,1L,0L,0L); long d;
    TEST("3D grid: n=64", g && g->n == 64);
    d = dijkstra(g->vertices, g->vertices + g->n - 1, g, NULL);
    TEST("3D grid: dist=9", d == 9);
    gb_recycle(g);

    { Graph *k4 = complete(4), *e4 = complement(k4,0,0,0);
      TEST("comp K4: empty", e4 && e4->m == 0);
      gb_recycle(e4); gb_recycle(k4); }

    { Graph *rg = random_graph(20,50,0,0,0,NULL,NULL,1,100,12345);
      Vertex *v; Arc *a; int ok = 1;
      if (rg) {
          for (v = rg->vertices; v < rg->vertices+rg->n; v++)
              for (a = v->arcs; a; a = a->next)
                  if (a->len < 1 || a->len > 100) { ok = 0; break; }
          TEST("rand lens", ok);
          gb_recycle(rg);
      }
    }
    printf("  integration ........ OK\n");
}

int main(void)
{
    printf("\n═══ Stanford GraphBase Library — Test Suite ═══\n\n");
    test_flip();
    test_graph_core();
    test_hash();
    test_sort();
    test_board();
    test_complement();
    test_product();
    test_gunion();
    test_rand();
    test_dijkstra();
    test_save_restore();
    test_integration();
    printf("\n───────────────────────────────────────────────\n");
    printf("  Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("───────────────────────────────────────────────\n\n");
    return tests_failed ? 1 : 0;
}
