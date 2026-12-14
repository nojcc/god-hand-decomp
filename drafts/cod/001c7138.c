/* sn-2.95.3-136 */
/* NON_MATCHING func_001C7138: matches retail with &sum bound in cVec_sumOf and read through
 * the binding at the copy out of it (EM_VEC_SUB binds the address of its temporary the same
 * way); without it, 19 words differ. Needs the cOmSub.h vectors at 0x70..0xE0
 * (progress/nm_work/s1213/1c7138/header_changes.md) to compile. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cOmSub.h"
#include "godhand/vu0.h"

/* *out = a + b in x, y and z, through two quadword temporaries. s_ is bound to &sum before
 * the first copy so that &sum is computed at the top of each sum, as in retail (0x1C714C). */
static __inline__ void cVec_sumOf(cVec *a, cVec *b, cVec *out)
{
    cVec ret;
    cVec sum;
    cVec *s_ = &sum;

    VU0_LQC2_SQC2_MEM(4, &sum, a);
    VU0_VADD_XYZ_IP(&sum, 0, b);
    VU0_LQC2_SQC2_MEM(4, &ret, s_);
    cVec_copy3(out, &ret);
}

/* Set the walk's end points. Reversed: the goal is base plus travel and the start is the base;
 * otherwise the goal is the base and the start is base plus travel. Position and rotation
 * alike. */
__attribute__((section(".text.func_001C7138")))
void func_001C7138(cOmSub *self)
{
    if (self->reverse == COMSUB_REVERSED) {
        cVec_sumOf(&self->basePos, &self->movePos, &self->goalPos);
        cVec_sumOf(&self->baseRot, &self->moveRot, &self->goalRot);
        cVec_copy3(&self->startPos, &self->basePos);
        cVec_copy3(&self->startRot, &self->baseRot);
    } else {
        cVec_copy3(&self->goalPos, &self->basePos);
        cVec_copy3(&self->goalRot, &self->baseRot);
        cVec_sumOf(&self->basePos, &self->movePos, &self->startPos);
        cVec_sumOf(&self->baseRot, &self->moveRot, &self->startRot);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001C7138);
#endif
