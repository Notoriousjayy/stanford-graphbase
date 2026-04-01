/*
 * gb_sort.h — Linked-list radix sort
 *
 * Derived from Donald E. Knuth's gb_sort.w (© Stanford University 1993).
 */

#ifndef GB_SORT_H
#define GB_SORT_H

#ifdef __cplusplus
extern "C" {
#endif

extern void  gb_linksort(void *l);
extern char *gb_sorted[];

#ifdef __cplusplus
}
#endif

#endif /* GB_SORT_H */
