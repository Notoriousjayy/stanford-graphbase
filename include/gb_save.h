/*
 * gb_save.h — Graph serialisation / deserialisation
 *
 * Derived from Donald E. Knuth's gb_save.w (© Stanford University 1993).
 */

#ifndef GB_SAVE_H
#define GB_SAVE_H

#include "gb_graph.h"

#ifdef __cplusplus
extern "C" {
#endif

extern long   save_graph(Graph *g, char *f);
extern Graph *restore_graph(char *f);

#ifdef __cplusplus
}
#endif

#endif /* GB_SAVE_H */
