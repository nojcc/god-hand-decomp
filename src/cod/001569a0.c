/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"

/* d = a x b, with w set to 1. */
static __inline__ void cVec_cross(cVec *d, cVec *a, cVec *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
    d->w = 1.0f;
}

/* The in-plane direction across the edge a-b of triangle a, b, c: e1 x (e1 x e2).
 * Retail copies the second subtraction's return slot into e2 without operator='s
 * self-check (CVEC_SET_SUB on e2 emits the extra branch: 77 vs 72 words). */
__attribute__((section(".text.func_001569A0")))
cVec *func_001569A0(cVec *out, cVec *a, cVec *b, cVec *c)
{
    cVec e1;
    cVec e2;
    CVEC_TEMPS;

    CVEC_ZERO(e1);
    CVEC_ZERO(e2);
    CVEC_SET_SUB(e1, b, a);
    CVEC_SUB(c, a);
    e2.x = ret_.x;
    e2.y = ret_.y;
    e2.z = ret_.z;
    cVec_cross(&ret_, &e1, &e2);
    cVec_cross(out, &e1, &ret_);
    return out;
}
