/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cOmThrow.h"
#include "godhand/vu0.h"

/* Drop the object in sub6A0, when there is one: let it fall from 1.6 above the player and
 * clear sub6A0. The vector built in v is never passed on. */
__attribute__((section(".text.func_0012B928")))
void func_0012B928(pl00 *self)
{
    cOmThrow *p = self->sub6A0;

    if (p != 0) {
        float v[4];

        VU0_SQC2_VF0(v, 0);
        v[0] = 0.0f;
        v[1] = 0.1f;
        v[2] = 0.0f;
        cOmThrow_SetFall(p);
        {
            cVec *dst = self->sub6A0->base.pos;
            cVec *src = self->base.pos;

            if (dst != src) {
                dst->x = src->x;
                dst->y = src->y;
                dst->z = src->z;
            }
        }
        self->sub6A0->base.pos->y += 1.6f;
        {
            cOmThrow *q = self->sub6A0;
            cVec *d = &q->base.posA;
            cVec *pf = q->base.pos;

            if (d != pf) {
                d->x = pf->x;
                d->y = pf->y;
                d->z = pf->z;
            }
            self->sub6A0 = 0;
        }
    }
}
