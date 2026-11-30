/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"

/* dst = *src * s (cVec::operator*, binding s_ and t_ before the VU0 copy). */
#define CVEC_MUL_TO(dst, src, s)                                \
    {                                                           \
        float s_ = (s);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &tmp_, src);                       \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s_);                       \
        VU0_LQC2_SQC2_MEM(4, &(dst), t_);                       \
    }

/* dst = *src / d (cVec::operator/, copying *src to tmp_ then scaling by 1.0f / d). */
#define CVEC_DIV_TO(dst, src, d)                                \
    {                                                           \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &tmp_, src);                       \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, 1.0f / (d));               \
        VU0_LQC2_SQC2_MEM(4, &(dst), t_);                       \
    }

/* Compute the launch velocity to carry an object from start to end along a
 * parabola peaking height above max(start->y, end->y) under gravity; when
 * height <= 0, return end - start directly. */
__attribute__((section(".text.cOmBase_calcParabolaVector")))
void cOmBase_calcParabolaVector(cOmBase *self, cVec *out, cVec *start, cVec *end, float height, float gravity)
{
    cVec ret_ __attribute__((aligned(16)));
    cVec sub_ __attribute__((aligned(16)));
    cVec tmp_ __attribute__((aligned(16)));
    float peak;
    float totalT;
    float tDown;
    float vy;

    if (height <= 0.0f) {
        VU0_ZERO_VSUB_XYZ_MEM(&sub_, 0, end, start);
        VU0_LQC2_SQC2_MEM(4, &ret_, &sub_);
        CVEC_FROM_RET(*out);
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

    VU0_ZERO_VSUB_XYZ_MEM(&sub_, 0, end, start);
    VU0_LQC2_SQC2_MEM(4, &ret_, &sub_);
    CVEC_FROM_RET(*out);

    CVEC_MUL_TO(sub_, out, 1.0f);
    CVEC_DIV_TO(ret_, &sub_, totalT);
    CVEC_FROM_RET(*out);

    FPU_SQRT_S(vy, gravity * -2.0f * (peak - start->y));
    out->y = vy;
}
