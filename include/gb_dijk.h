/*
 * gb_dijk.h — Dijkstra's shortest-path algorithm
 *
 * Derived from Donald E. Knuth's gb_dijk.w (© Stanford University 1993).
 */

#ifndef GB_DIJK_H
#define GB_DIJK_H

#include "gb_graph.h"

#ifdef __cplusplus
extern "C" {
#endif

#define dist     z.I
#define backlink y.V
#define hh_val   x.I
#define print_dijkstra_result p_dijkstra_result

extern long dijkstra(Vertex *uu, Vertex *vv, Graph *gg,
                     long (*hh)(Vertex *));
extern void print_dijkstra_result(Vertex *vv);

/* Priority-queue function pointers (replaceable by user) */
extern void    (*init_queue)(long d);
extern void    (*enqueue)(Vertex *v, long d);
extern void    (*requeue)(Vertex *v, long d);
extern Vertex *(*del_min)(void);

/* Built-in doubly-linked-list queue */
extern void    init_dlist(long d);
extern void    enlist(Vertex *v, long d);
extern void    reenlist(Vertex *v, long d);
extern Vertex *del_first(void);

/* Built-in bucket queue (arc lengths < 128) */
extern void    init_128(long d);
extern void    enq_128(Vertex *v, long d);
extern void    req_128(Vertex *v, long d);
extern Vertex *del_128(void);

#ifdef __cplusplus
}
#endif

#endif /* GB_DIJK_H */
