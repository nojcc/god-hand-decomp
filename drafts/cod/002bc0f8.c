/* sn-2.95.3-136, fp_hazard_rules fdiv,mtc1,fpfence */
/* Stepped capsule test: returns 1 when a line from the radius-ordered pair comes within the summed
 * radius of the other segment (LengthPositionToGivenLine at 0x2BC268, 0x2BC290, 0x2BC41C),
 * 0 otherwise. The frame, the copies, the radius sum (0x2BC270, 0x2BC280) and the stepping
 * loop match. Retail converts the step count in place (cvt.w.s $f1, $f1 at 0x2BC2CC); this
 * build writes f0. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/lineGeom.h"

__attribute__((section(".text.func_002BC0F8")))
int func_002BC0F8(cVec *a0, cVec *a1, float r0, float len0, cVec *b0, cVec *b1, float r1,
                  float len1)
{
    cVec p0;
    cVec p1;
    cVec q0;
    cVec q1;
    cVec dir;
    cVec ret;
    cVec tmp;
    float rA;
    float lenA;
    float rB;
    float q;
    float step;
    unsigned int steps;
    unsigned int i;
    cVec *tp;

    CVEC_ZERO(p0);
    CVEC_ZERO(p1);
    CVEC_ZERO(q0);
    CVEC_ZERO(q1);
    /* One pass, as WEIGHT6 in 002f5020.cc: the loop depth on these references puts rA in f21 and
     * lenA in f22, as retail does (div.s $f1, $f22, $f21 at 0x2BC2B0). Without it: 9 differing
     * insns, rA and lenA swapped. */
    do {
        if (r1 < r0) {
            CVEC_ASSIGN(p0, a0);
            rA = r0;
            CVEC_ASSIGN(p1, a1);
            lenA = len0;
            CVEC_ASSIGN(q0, b0);
            CVEC_ASSIGN(q1, b1);
            rB = r1;
        } else {
            CVEC_ASSIGN(p0, b0);
            rA = r1;
            CVEC_ASSIGN(p1, b1);
            lenA = len1;
            CVEC_ASSIGN(q0, a0);
            CVEC_ASSIGN(q1, a1);
            rB = r0;
        }
        if (LengthPositionToGivenLine(&p0, &q0, &q1, 0) <= rB + rA) {
            return 1;
        }
        if (LengthPositionToGivenLine(&p1, &q0, &q1, 0) <= rB + rA) {
            return 1;
        }
        q = lenA / rA;
    } while (0);
    steps = 0;
    if (!(q < 0.0f)) {
        steps = (int)q;
    }
    step = lenA / (float)(steps + 1);
    CVEC_ZERO(dir);
    /* Retail sets s3 to &tmp (0x2BC324) and loads through it (0x2BC33C, 0x2BC3C0). */
    tp = &tmp;
    VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &p1, &p0);
    VU0_LQC2(4, tp, 0);
    VU0_SQC2_MEM(4, &ret, 0);
    dir.x = ret.x;
    dir.y = ret.y;
    dir.z = ret.z;
    cVec_unitOf(&tmp, &dir);
    VU0_LQC2(4, tp, 0);
    VU0_SQC2_MEM(4, &ret, 0);
    dir.x = ret.x;
    dir.y = ret.y;
    dir.z = ret.z;
    CVEC_MUL_SCALAR(dir, step);
    for (i = 0; i < steps; i++) {
        CVEC_ADD_TO(p0, &dir);
        if (LengthPositionToGivenLine(&p0, &q0, &q1, 0) <= rB + rA) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_002BC0F8);
#endif
