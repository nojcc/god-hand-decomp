/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

extern cVec D_00747B00;                 /* zero vector */

/* *dst = half the vector from the partner part the record names to the
 * partner part at self->part (world positions); returns dst. */
__attribute__((section(".text.func_002F5588")))
cVec *func_002F5588(cVec *dst, LinkObj *self)
{
    cVec half;
    cVec from;
    int frame[3];
    cVec to;
    cParts *p;

    CVEC_COPY(half, &D_00747B00);
    p = (cParts *)cOmBase_childAtIdx(self->partner, frame, self->rec->part);
    vec4_set_point(&from.x, p->mtx[12], p->mtx[13], p->mtx[14]);
    p = (cParts *)cOmBase_childAtIdx(self->partner, frame, self->part);
    vec4_set_point(&to.x, p->mtx[12], p->mtx[13], p->mtx[14]);
    half.x = (to.x - from.x) * 0.5f;
    half.y = (to.y - from.y) * 0.5f;
    half.z = (to.z - from.z) * 0.5f;
    CVEC_STORE(dst, half);
    return dst;
}
