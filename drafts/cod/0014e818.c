/* NON_MATCHING func_0014E818 (sn-2.95.3-136): matches retail (42 insns, 3 relocs), waiting on a
 * ruling for the bound b_ below (decisions_needed.md). VU0_ZERO_VSUB_XYZ_MEM in its place is 4
 * words off: self->pos and the work vector's address swap v0 and v1. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/cCamera.h"
#include "godhand/vu0.h"

/* The frame: the direction to the target and the subtraction's work vector. */
typedef struct TurnFrame {
    cVec dir;
    cVec work;
} TurnFrame;

extern float capVu0Atan2(float y, float x);

/* Turns the object toward a point by at most maxStep radians. */
__attribute__((section(".text.func_0014E818")))
void func_0014E818(cGameObj *self, cVec *target, float maxStep)
{
    TurnFrame f;
    float diff;
    float step;

    {
        /* bound before the zero store, as operator- binds it */
        cVec *b_ = self->pos;

        VU0_SQC2_VF0_MEM(&f, (int)&((TurnFrame *)0)->work);
        VU0_VSUB_XYZ_MEM(&f, (int)&((TurnFrame *)0)->work, target, b_);
    }
    VU0_LQC2(4, &f.work, 0);
    VU0_SQC2(4, &f, 0);
    diff = Adjust_theta(capVu0Atan2(f.dir.x, f.dir.z) - self->rot.y);
    if (diff < -maxStep) {
        step = -maxStep;
    } else if (maxStep < diff) {
        step = maxStep;
    } else {
        step = diff;
    }
    self->rot.y += step;
    self->rot.y = Adjust_theta(self->rot.y);
}
#else
INCLUDE_ASM("asm/nonmatching", func_0014E818);
#endif
