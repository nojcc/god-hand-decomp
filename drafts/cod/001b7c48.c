/* NON_MATCHING cOmBase_calcParabolaVector (sn-2.95.3-136): matches only through float s = 1.0f, a
 * constant held in a local; 5 words off without it. Moved back from src/cod on 2026-12-04 (review
 * of work); config was {"path": "src/cod/001b7c48.c", "compiler": "sn-2.95.3-136",
 * "fp_hazard_rules": "fdivdep,sqrt"}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"

/* Frame temporaries in retail's stack order: operator return slot, subtraction
 * result, and scalar-scale scratch. */
typedef struct ParabolaFrame {
    cVec ret;
    cVec sub;
    cVec tmp;
} ParabolaFrame;

/* Compute the launch velocity to carry an object from start to end along a
 * parabola peaking height above max(start->y, end->y) under gravity; when
 * height <= 0, store end - start directly and return. */
__attribute__((section(".text.cOmBase_calcParabolaVector"))) void
cOmBase_calcParabolaVector(cOmBase *self, cVec *out, cVec *start, cVec *end, float height,
                           float gravity) {
    ParabolaFrame f;
    float peak;
    float totalT;
    float tDown;
    float vy;

    if (height <= 0.0f) {
        cVec *r = &f.ret;

        VU0_ZERO_VSUB_XYZ_MEM(&f.sub, 0, end, start);
        VU0_LQC2_SQC2_MEM(4, &f.ret, &f.sub);
        if (out != r) {
            out->x = f.ret.x;
            out->y = f.ret.y;
            out->z = f.ret.z;
        }
        return;
    }

    if (end->y < start->y) {
        peak = height + start->y;
    } else {
        peak = height + end->y;
    }
    FPU_SQRT_S(totalT, (peak - start->y) * -2.0f / gravity);
    FPU_SQRT_S(tDown, (peak - end->y) * -2.0f / gravity);
    totalT += tDown;

    {
        cVec *r = &f.ret;

        VU0_ZERO_VSUB_XYZ_MEM(&f.sub, 0, end, start);
        VU0_LQC2_SQC2_MEM(4, &f.ret, &f.sub);
        if (out != r) {
            out->x = f.ret.x;
            out->y = f.ret.y;
            out->z = f.ret.z;
        }
    }
    {
        /* Binding s and t before the VU0 copy matches cVec::operator*; inlining
         * 1.0f is 5 words off and dropping t is 8 words off. */
        float s = 1.0f;
        cVec *t = &f.tmp;

        VU0_LQC2_SQC2_MEM(4, &f.tmp, out);
        VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
        VU0_LQC2_SQC2_MEM(4, &f.sub, t);
    }
    {
        /* Self-check on r matches cVec::operator= (dropping it is 100 vs 103 words). */
        cVec *r = &f.ret;

        VU0_LQC2_SQC2_MEM(4, &f.tmp, &f.sub);
        VU0_VSCALE_XYZ_MEM(&f.tmp, 0, 1.0f / totalT);
        VU0_LQC2_SQC2_MEM(4, &f.ret, &f.tmp);
        if (out != r) {
            out->x = f.ret.x;
            out->y = f.ret.y;
            out->z = f.ret.z;
        }
    }

    FPU_SQRT_S(vy, gravity * -2.0f * (peak - start->y));
    out->y = vy;
}
#else
INCLUDE_ASM("asm/nonmatching", cOmBase_calcParabolaVector);
#endif
