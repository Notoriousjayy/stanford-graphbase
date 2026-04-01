/*
 * gb_basic.h — Classical graph generators and transformers
 *
 * Derived from Donald E. Knuth's gb_basic.w (© Stanford University 1993).
 */

#ifndef GB_BASIC_H
#define GB_BASIC_H

#include "gb_graph.h"

#ifdef __cplusplus
extern "C" {
#endif

extern Graph *board(long n1, long n2, long n3, long n4,
                    long piece, long wrap, long directed);
extern Graph *simplex(unsigned long n, long n0, long n1,
                      long n2, long n3, long n4, long directed);
extern Graph *subsets(unsigned long n, long n0, long n1,
                      long n2, long n3, long n4,
                      unsigned long size_bits, long directed);
extern Graph *perms(long n0, long n1, long n2, long n3, long n4,
                    long max_inv, long directed);
extern Graph *parts(unsigned long n, unsigned long max_parts,
                    unsigned long max_size, long directed);
extern Graph *binary(unsigned long n, unsigned long max_height,
                     long directed);

extern Graph *complement(Graph *g, long copy, long self, long directed);
extern Graph *gunion(Graph *g, Graph *gg, long multi, long directed);
extern Graph *intersection(Graph *g, Graph *gg, long multi, long directed);
extern Graph *lines(Graph *g, long directed);
extern Graph *product(Graph *g, Graph *gg, long type, long directed);
extern Graph *induced(Graph *g, char *description, long self,
                      long multi, long directed);

#define complete(n)    board((long)(n), 0L, 0L, 0L, -1L, 0L, 0L)
#define transitive(n)  board((long)(n), 0L, 0L, 0L, -1L, 0L, 1L)
#define empty(n)       board((long)(n), 0L, 0L, 0L,  2L, 0L, 0L)
#define circuit(n)     board((long)(n), 0L, 0L, 0L,  1L, 1L, 0L)
#define cycle(n)       board((long)(n), 0L, 0L, 0L,  1L, 1L, 1L)
#define cartesian 0
#define direct    1
#define strong    2

#define disjoint_subsets(n, k) \
    subsets((long)(k), 1L, (long)(1-(n)), 0L, 0L, 0L, 1L, 0L)
#define petersen() disjoint_subsets(5, 2)
#define all_perms(n, dir) perms((long)(1-(n)),0L,0L,0L,0L,0L,(long)(dir))
#define all_parts(n, dir) parts((long)(n), 0L, 0L, (long)(dir))
#define all_trees(n, dir) binary((long)(n), 0L, (long)(dir))

#ifdef __cplusplus
}
#endif

#endif /* GB_BASIC_H */
