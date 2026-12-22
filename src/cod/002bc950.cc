/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 141 for 140 instructions. C++ gives the frame: the step point p
 * takes the return slot's place at sp + 0x10 (0x2BCB10). */
extern "C" {

#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"
#include "godhand/cCollisionSolid.h"

/* Stepped box test: returns 1 when a, b or one of the points between them, spaced at most r
 * apart, passes func_002BB868 with box and r (0x2BC98C, 0x2BC9A0, 0x2BCB38), 0 otherwise. The two
 * blocks give p the return slot's place at sp + 0x10 (0x2BCB10); with p and ret_ declared at
 * the top, 141 for 140 instructions. The step count is fpu_truncNonNeg's: retail converts in
 * place (cvt.w.s $f1, $f1 at 0x2BC9D4); steps = (int)q converts into $f0: 2 words differ
 * (of 140). */
__attribute__((section(".text.func_002BC950")))
int func_002BC950(cVec *a, cVec *b, float r, float len, cVec *box)
{
    cVec dir;
    float q;
    float step;
    unsigned int steps;
    unsigned int i;

    if (func_002BB868(a, r, box) == 1) {
        return 1;
    }
    if (func_002BB868(b, r, box) == 1) {
        return 1;
    }
    q = len / r;
    steps = fpu_truncNonNeg(q);
    step = len / (steps + 1);
    CVEC_ZERO(dir);
    {
        CVEC_TEMPS;

        CVEC_SET_SUB(dir, b, a);
        cVec_unitOf(&tmp_, &dir);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        CVEC_FROM_RET(dir);
    }
    CVEC_MUL_SCALAR(dir, step);
    {
        cVec p;

        CVEC_COPY(p, a);
        for (i = 0; i < steps; i++) {
            CVEC_ADD_TO(p, &dir);
            if (func_002BB868(&p, r, box) == 1) {
                return 1;
            }
        }
    }
    return 0;
}

}
