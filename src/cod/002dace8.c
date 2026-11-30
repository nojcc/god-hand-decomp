/* sn-2.95.3-136 matched TU. */
#include "godhand/capVu0.h"
#include "godhand/cOmBase.h"
#include "godhand/sceVu0Fn.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"

extern void func_0030A700(void *dst, void *src, float rx);
extern void sceVu0RotMatrixY(void *dst, void *src, float ry);
extern void sceVu0InversMatrix(float *dst, float *src);

/* Check whether pt lies in the box along the segment from -> to (length deep,
 * halfW + r wide, halfH + r high); on a hit, optionally output axis distance and point. */
__attribute__((section(".text.func_002DACE8")))
int func_002DACE8(cVec *from, cVec *to, cVec *pt, float *dist, cVec *onAxis, float halfW, float halfH,
                  float r)
{
    cVec d;
    cVec tmp;
    float m[16];
    float inv[16];
    cVec p;
    cVec t;
    cVec q;
    float flat;
    float len;

    VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, to, from);
    VU0_LQC2_SQC2_MEM(4, &d, &tmp);
    FPU_SQRT_S(flat, d.x * d.x + d.z * d.z);
    FPU_SQRT_S(len, d.x * d.x + d.y * d.y + d.z * d.z);
    {
        float *pm = m; /* load-bearing: removing pm shifts 5 insns */
        VU0_VMOVE_XYZW(4, 0);
        VU0_VMR32_XYZW(5, 4);
        VU0_VMR32_XYZW(6, 5);
        VU0_VMR32_XYZW(7, 6);
        VU0_SQC2(4, pm, 0x30);
        VU0_SQC2(5, pm, 0x20);
        VU0_SQC2(6, pm, 0x10);
        VU0_SQC2(7, pm, 0x0);
    }
    func_0030A700(m, m, -capVu0Atan2(d.y, flat));
    sceVu0RotMatrixY(m, m, capVu0Atan2(d.x, d.z));
    sceVu0CopyVector(&m[12], from);
    sceVu0InversMatrix(inv, m);
    {
        cVec *pp = &p; /* load-bearing: keeps &p in saved register */
        VU0_LQC2_SQC2_MEM(4, &p, pt);
        cVec_applyMatrix(pp, inv);
        VU0_LQC2_SQC2_MEM(4, &tmp, pp);
    }
    if (!(0.0f < tmp.z) || !(tmp.z < len)) {
        return 0;
    }
    if (!(-(halfH + r) < tmp.y) || !(tmp.y < halfH + r)) {
        return 0;
    }
    if (-(halfW + r) < tmp.x && tmp.x < halfW + r) {
        if (dist != 0) {
            float dd;
            FPU_SQRT_S(dd, tmp.x * tmp.x + tmp.y * tmp.y);
            *dist = dd;
        }
        if (onAxis != 0) {
            cVec *pq = &q; /* load-bearing: removing pq shifts 15 insns */
            cVec_set4(&p, 0.0f, 0.0f, tmp.z, 1.0f);
            VU0_LQC2_SQC2_MEM(4, &q, &p);
            cVec_applyMatrix(pq, m);
            VU0_LQC2_SQC2_MEM(4, &t, pq);
            cVec_copy3(onAxis, &t);
        }
        return 1;
    }
    return 0;
}
