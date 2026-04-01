/*
 * gb_rand.h — Random graph generators
 *
 * Derived from Donald E. Knuth's gb_rand.w (© Stanford University 1993).
 */

#ifndef GB_RAND_H
#define GB_RAND_H

#include "gb_graph.h"

#ifdef __cplusplus
extern "C" {
#endif

#define random_graph   r_graph
#define random_bigraph r_bigraph
#define random_lengths r_lengths

extern Graph *random_graph(unsigned long n, unsigned long m,
                           long multi, long self, long directed,
                           long *dist_from, long *dist_to,
                           long min_len, long max_len, long seed);
extern Graph *random_bigraph(unsigned long n1, unsigned long n2,
                             unsigned long m, long multi,
                             long *dist1, long *dist2,
                             long min_len, long max_len, long seed);
extern long   random_lengths(Graph *g, long directed,
                             long min_len, long max_len,
                             long *dist, long seed);

#ifdef __cplusplus
}
#endif

#endif /* GB_RAND_H */
