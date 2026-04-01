/*
 * gb_sort.c — Linked-list radix sort
 *
 * Derived from Donald E. Knuth's gb_sort.w (© Stanford University 1993).
 * Six-pass radix-256 sort with randomised tie-breaking.
 */

#include "gb_sort.h"
#include "gb_flip.h"
#include <stddef.h>

typedef struct node_struct {
    long key;
    struct node_struct *link;
} node;

static node *sort_internal[256];
static node *alt_sorted[256];

char *gb_sorted[256];

void gb_linksort(void *l)
{
    register long k;
    register node **pp;
    register node *p, *q;

    /* Pass 1: random → alt_sorted */
    for (pp = alt_sorted + 255; pp >= alt_sorted; pp--) *pp = NULL;
    for (p = (node *)l; p; p = q) {
        k = gb_next_rand() >> 23;
        q = p->link; p->link = alt_sorted[k]; alt_sorted[k] = p;
    }

    /* Pass 2: random → sort_internal */
    for (pp = sort_internal + 255; pp >= sort_internal; pp--) *pp = NULL;
    for (pp = alt_sorted + 255; pp >= alt_sorted; pp--)
        for (p = *pp; p; p = q) {
            k = gb_next_rand() >> 23;
            q = p->link; p->link = sort_internal[k]; sort_internal[k] = p;
        }

    /* Pass 3: low byte → alt_sorted */
    for (pp = alt_sorted + 255; pp >= alt_sorted; pp--) *pp = NULL;
    for (pp = sort_internal + 255; pp >= sort_internal; pp--)
        for (p = *pp; p; p = q) {
            k = p->key & 0xff;
            q = p->link; p->link = alt_sorted[k]; alt_sorted[k] = p;
        }

    /* Pass 4: second byte → sort_internal */
    for (pp = sort_internal + 255; pp >= sort_internal; pp--) *pp = NULL;
    for (pp = alt_sorted; pp < alt_sorted + 256; pp++)
        for (p = *pp; p; p = q) {
            k = (p->key >> 8) & 0xff;
            q = p->link; p->link = sort_internal[k]; sort_internal[k] = p;
        }

    /* Pass 5: third byte → alt_sorted */
    for (pp = alt_sorted + 255; pp >= alt_sorted; pp--) *pp = NULL;
    for (pp = sort_internal + 255; pp >= sort_internal; pp--)
        for (p = *pp; p; p = q) {
            k = (p->key >> 16) & 0xff;
            q = p->link; p->link = alt_sorted[k]; alt_sorted[k] = p;
        }

    /* Pass 6: high byte → sort_internal → gb_sorted */
    for (pp = sort_internal + 255; pp >= sort_internal; pp--) *pp = NULL;
    for (pp = alt_sorted; pp < alt_sorted + 256; pp++)
        for (p = *pp; p; p = q) {
            k = (p->key >> 24) & 0xff;
            q = p->link; p->link = sort_internal[k]; sort_internal[k] = p;
        }

    { int i; for (i = 0; i < 256; i++) gb_sorted[i] = (char *)sort_internal[i]; }
}
