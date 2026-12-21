/* sn-2.95.3-136 */
#include "include_asm.h"
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/cutCmd.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vecInline.h"

extern char D_00586AF0[];               /* cEvent */

#define BUST_CHILD     29
#define BUST_MAX_TILT  0.5235988f

#ifdef NON_MATCHING

/* Child number idx of the prop, or 0 when idx is out of range; writes the child count to *frame
 * (cGameObj_childAt's shape, on the prop's own children). */
static __inline__ cOmBase *cObjSimple_childAt(cObjSimple *self, int *frame, int idx)
{
    int n;

    *frame = n = self->partNum;
    if (idx >= 0 && idx < n) {
        return self->children[idx];
    }
    return 0;
}
/* Swing child 29 (the bust) of the prop: the anchor's motion since last frame,
 * taken into the bust's frame, tilts it about x (up to 30 degrees either way)
 * and a damped spring pulls the tilt back. A cut at frame 0, or flags bit 0,
 * resets the swing. Still differs from retail: retail multiplies by a 1.0
 * held in $f20 at run time (1.0 * 0.2 and the spring term times 1.0), and
 * keeps &bustPos, &bustPrevPos and &bustVel in saved registers. */
__attribute__((section(".text.cObjSimple_MoveBust")))
void cObjSimple_MoveBust(cObjSimple *self)
{
    int frame[3];
    float inv[16];
    cVec v;
    CVEC_TEMPS;
    cOmBase *root;
    cOmBase *bust;
    float tilt;

    root = cObjSimple_childAt(self, frame, 0);
    bust = cObjSimple_childAt(self, frame, BUST_CHILD);
    if (bust == 0) {
        return;
    }
    CVEC_ZERO(v);
    vec4_set_point(&ret_.x, root->mtx[12], root->mtx[13], root->mtx[14]);
    CVEC_FROM_RET(self->bustPos);
    CVEC_SUB(&self->bustPos, &self->bustPrevPos);
    v.x = ret_.x;
    v.z = ret_.z;
    v.y = 0.0f;
    CVEC_ADD_TO(self->bustVel, &v);
    MtxInverse(inv, bust->mtx);
    CVEC_SET_APPLY(v, inv, &self->bustVel);
    tilt = -capVu0Atan2(v.y, __builtin_sqrtf(v.x * v.x + v.z * v.z));
    if (tilt > BUST_MAX_TILT) {
        tilt = BUST_MAX_TILT;
    }
    if (tilt < -BUST_MAX_TILT) {
        tilt = -BUST_MAX_TILT;
    }
    bust->rot.x += tilt * 0.5f;
    bust->rot.x += self->bustSwing;
    if (cEvent_getCutFrame(D_00586AF0) == 0.0f || (self->unk2F0 & 1)) {
        bust->rot.x = 0.0f;
        self->bustSwing = 0.0f;
    }
    if (bust->rot.x > BUST_MAX_TILT) {
        bust->rot.x = BUST_MAX_TILT;
        self->bustSwing = 0.0f;
    }
    if (bust->rot.x < -BUST_MAX_TILT) {
        bust->rot.x = -BUST_MAX_TILT;
        self->bustSwing = 0.0f;
    }
    self->bustSwing *= 0.8f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.03f;
    self->bustSwing += -bust->rot.x * 0.5f;
    sceVu0ApplyMatrix(&v, bust->mtx, &v);
    CVEC_ASSIGN_VEC(self->bustVel, v);
    CVEC_ASSIGN_VEC(self->bustPrevPos, self->bustPos);
}
#else
INCLUDE_ASM("asm/nonmatching", cObjSimple_MoveBust);
#endif
