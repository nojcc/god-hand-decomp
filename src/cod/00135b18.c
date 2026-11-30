/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/vu0.h"

typedef struct TriFrame {
    cVec near;                  /* 0x00 */
    cVec mid;                   /* 0x10 */
    cVec sum;                   /* 0x20 */
    cVec ret;                   /* 0x30 */
    cVec tmp;                   /* 0x40 */
} TriFrame;

static __inline__ float maxf(float a, float b)
{
    return a < b ? b : a;
}

__attribute__((section(".text.SphereTriangle")))
int SphereTriangle(cVec *center, float radius, cVec *a, cVec *b, cVec *c, cVec *hit)
{
    TriFrame f __attribute__((aligned(16)));
    cVec *tmp;
    float da;
    float db;
    float dc;
    float m;
    float rr;

    VU0_SQC2_VF0_MEM(&f.near, 0);
    /* Binding tmp after zeroing near keeps retail's addiu order. */
    tmp = &f.tmp;
    VU0_LQC2_SQC2_MEM(4, &f.tmp, a);
    VU0_VADD_XYZ_IP(&f.tmp, 0, b);
    VU0_LQC2_SQC2_MEM(4, &f.ret, tmp);

    VU0_LQC2_SQC2_MEM(4, &f.tmp, &f.ret);
    VU0_VADD_XYZ_IP(&f.tmp, 0, c);
    VU0_LQC2_SQC2_MEM(4, &f.sum, tmp);

    VU0_LQC2_SQC2_MEM(4, &f.tmp, &f.sum);
    VU0_VSCALE_XYZ_MEM(&f.tmp, 0, 0.333333343f);
    VU0_LQC2_SQC2_MEM(4, &f.mid, tmp);

    da = cVec_distSq(&f.mid, a);
    db = cVec_distSq(&f.mid, b);
    dc = cVec_distSq(&f.mid, c);
    m = maxf(db, da);
    m = maxf(m, dc);
    rr = radius * radius;
    if (m + rr < cVec_distSq(center, &f.mid)) {
        return 0;
    }
    func_00135348(&f.near, center, a, b, c);
    if (cVec_distSq(center, &f.near) <= rr) {
        if (hit != 0) {
            cVec_copy3(hit, &f.near);
        }
        return 1;
    }
    return 0;
}
