/*
 * gb_flip.h — Portable pseudo-random number generator
 *
 * Derived from Donald E. Knuth's gb_flip.w (© Stanford University 1993).
 */

#ifndef GB_FLIP_H
#define GB_FLIP_H

#ifdef __cplusplus
extern "C" {
#endif

#define mod_diff(x, y)  (((x) - (y)) & 0x7fffffff)
#define two_to_the_31   ((unsigned long)0x80000000)
#define gb_next_rand()  (*(gb_fptr) >= 0 ? *(gb_fptr)-- : gb_flip_cycle())

extern long *gb_fptr;
extern long  gb_flip_cycle(void);
extern void  gb_init_rand(long seed);
extern long  gb_unif_rand(long m);

#ifdef __cplusplus
}
#endif

#endif /* GB_FLIP_H */
