/*
 * gb_flip.c — Portable pseudo-random number generator
 *
 * Derived from Donald E. Knuth's gb_flip.w (© Stanford University 1993).
 * Period 2^85 - 2^30.  Bit-identical across all platforms.
 */

#include "gb_flip.h"

static long A[56] = {-1};

long *gb_fptr = A;

long gb_flip_cycle(void)
{
    register long *ii, *jj;
    for (ii = &A[1], jj = &A[32]; jj <= &A[55]; ii++, jj++)
        *ii = mod_diff(*ii, *jj);
    for (jj = &A[1]; ii <= &A[55]; ii++, jj++)
        *ii = mod_diff(*ii, *jj);
    gb_fptr = &A[54];
    return A[55];
}

void gb_init_rand(long seed)
{
    register long i;
    register long prev = seed, next = 1;
    seed = prev = mod_diff(prev, 0);
    A[55] = prev;
    for (i = 21; i; i = (i + 21) % 55) {
        A[i] = next;
        next = mod_diff(prev, next);
        if (seed & 1) seed = 0x40000000 + (seed >> 1);
        else seed >>= 1;
        next = mod_diff(next, seed);
        prev = A[i];
    }
    (void)gb_flip_cycle();
    (void)gb_flip_cycle();
    (void)gb_flip_cycle();
    (void)gb_flip_cycle();
    (void)gb_flip_cycle();
}

long gb_unif_rand(long m)
{
    register unsigned long t = two_to_the_31 - (two_to_the_31 % m);
    register long r;
    do {
        r = gb_next_rand();
    } while (t <= (unsigned long)r);
    return r % m;
}
