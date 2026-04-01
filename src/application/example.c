/*
 * example.c — Demonstration of the Stanford GraphBase library
 *
 * Compile: make example
 */

#include "gb_graph.h"
#include "gb_basic.h"
#include "gb_rand.h"
#include "gb_dijk.h"
#include "gb_save.h"
#include "gb_flip.h"

static void print_info(Graph *g, const char *label)
{
    if (!g) { printf("  %-28s NULL\n", label); return; }
    printf("  %-28s n=%-6ld m=%-8ld id=%s\n", label, g->n, g->m, g->id);
}

int main(void)
{
    Graph *g, *g2, *g3;

    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║   Stanford GraphBase — Library Demonstration      ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n\n");

    /* §1 Classical graphs */
    printf("§1  Classical Graph Generation\n");
    printf("────────────────────────────────────────────────────\n");
    g = complete(6);       print_info(g, "K6:");          gb_recycle(g);
    g = circuit(8);        print_info(g, "C8:");          gb_recycle(g);
    g = board(8,8,0,0,5,0,0); print_info(g, "Knight 8x8:"); gb_recycle(g);
    g = empty(100);        print_info(g, "E100:");        gb_recycle(g);
    printf("\n");

    /* §2 Transformations */
    printf("§2  Graph Transformations\n");
    printf("────────────────────────────────────────────────────\n");
    g = circuit(5); g2 = complement(g,0,0,0);
    print_info(g2, "complement(C5):");
    gb_recycle(g2); gb_recycle(g);
    g = circuit(3); g2 = circuit(4);
    g3 = product(g, g2, cartesian, 0);
    print_info(g3, "C3 x C4 (cartesian):");
    gb_recycle(g3); gb_recycle(g2); gb_recycle(g);
    printf("\n");

    /* §3 Random graphs */
    printf("§3  Random Graph Generation\n");
    printf("────────────────────────────────────────────────────\n");
    g = random_graph(50,120,0,0,0,NULL,NULL,1,1,42);
    print_info(g, "G(50,120):"); gb_recycle(g);
    g = random_bigraph(10,15,40,0,NULL,NULL,1,50,0);
    print_info(g, "B(10,15,40):"); gb_recycle(g);
    printf("\n");

    /* §4 Dijkstra */
    printf("§4  Dijkstra's Algorithm\n");
    printf("────────────────────────────────────────────────────\n");
    g = gb_new_graph(5);
    { long i; char buf[4];
      for (i=0;i<5;i++) { sprintf(buf,"%c",(char)('A'+i));
          (g->vertices+i)->name = gb_save_string(buf); } }
    gb_new_arc(g->vertices+0, g->vertices+1, 4L);
    gb_new_arc(g->vertices+0, g->vertices+2, 2L);
    gb_new_arc(g->vertices+1, g->vertices+3, 3L);
    gb_new_arc(g->vertices+2, g->vertices+1, 1L);
    gb_new_arc(g->vertices+3, g->vertices+4, 2L);
    { long d = dijkstra(g->vertices, g->vertices+4, g, NULL);
      printf("  Shortest A->E = %ld\n  Path: ", d);
      print_dijkstra_result(g->vertices+4); }
    gb_recycle(g);
    printf("\n");

    /* §5 Save / restore */
    printf("§5  Save & Restore\n");
    printf("────────────────────────────────────────────────────\n");
    g = complete(5);
    save_graph(g, "/tmp/K5_demo.gb");
    g2 = restore_graph("/tmp/K5_demo.gb");
    if (g2) { printf("  Restored K5: n=%ld m=%ld  id_match=%s\n",
        g2->n, g2->m, strcmp(g->id,g2->id)==0?"yes":"no");
        gb_recycle(g2); }
    gb_recycle(g);
    printf("\n");

    /* §6 RNG verification */
    printf("§6  Random Number Generator\n");
    printf("────────────────────────────────────────────────────\n");
    gb_init_rand(-314159L);
    printf("  First:  %ld (expect 119318998)\n", gb_next_rand());
    { long j; for (j=1;j<=133;j++) gb_next_rand(); }
    printf("  After:  %ld (expect 748103812)\n", gb_unif_rand(0x55555555L));
    printf("\n══════════════════════════════════════════════════\n");
    printf("  All demonstrations complete.\n");
    printf("══════════════════════════════════════════════════\n\n");
    return 0;
}
