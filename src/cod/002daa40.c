/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/sceVu0.h"
#include "godhand/sceVu0Fn.h"
#include "godhand/vu0.h"

extern void func_0030A700(void *dst, void *src, float angle);
extern void sceVu0RotMatrixY(void *dst, void *src, float angle);
extern void sceVu0InversMatrix(void *dst, void *src);
extern void drawCircleLine(const void *p0, const void *p1, float r, unsigned int col);

typedef struct Frame2DAA {
    cVec d;          /* 0x00 */
    cVec local;      /* 0x10 */
    float m[4][4];   /* 0x20 */
    float inv[4][4]; /* 0x60 */
    cVec v;          /* 0xA0 */
    cVec out;        /* 0xB0 */
    cVec tmp;        /* 0xC0 */
} Frame2DAA;

__attribute__((section(".text.func_002DAA40")))
int func_002DAA40(const cVec *p0, const cVec *p1, const cVec *target, float *outDist, cVec *outPos, float r0, float r1)
{
    Frame2DAA f;
    float dx2, dz2, xz, len;
    float (*pm)[4];
    float (*pinv)[4];
    cVec *pv;
    cVec *ptmp;
    unsigned long flags;

    VU0_SQC2_VF0_MEM(&f.local, 0);
    VU0_LQC2(4, p1, 0);
    VU0_LQC2(5, p0, 0);
    VU0_VSUB_XYZ(4, 4, 5);
    VU0_SQC2_MEM(4, &f.local, 0);
    VU0_LQC2(4, &f.local, 0);
    VU0_SQC2_MEM(4, &f.d, 0);

    dx2 = f.d.x * f.d.x;
    dz2 = f.d.z * f.d.z;
    FPU_SQRT_S(xz, dx2 + dz2);
    FPU_SQRT_S(len, dx2 + f.d.y * f.d.y + dz2);

    pm = f.m;
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2_MEM(4, pm, 0x30);
    VU0_SQC2_MEM(5, pm, 0x20);
    VU0_SQC2_MEM(6, pm, 0x10);
    VU0_SQC2(7, pm, 0x00);

    func_0030A700(pm, pm, -capVu0Atan2(f.d.y, xz));
    sceVu0RotMatrixY(pm, pm, capVu0Atan2(f.d.x, f.d.z));
    sceVu0CopyVector(f.m[3], (void *)p0);
    pinv = f.inv;
    sceVu0InversMatrix(pinv, pm);

    pv = &f.v;
    VU0_LQC2(4, target, 0);
    VU0_SQC2_MEM(4, &f.v, 0);
    sceVu0ApplyMatrix(pv, pinv, pv);
    VU0_LQC2(4, pv, 0);
    VU0_SQC2_MEM(4, &f.local, 0);

    if (0.0f < f.local.z && f.local.z < len) {
        float dist;
        FPU_SQRT_S(dist, f.local.x * f.local.x + f.local.y * f.local.y);
        if (dist < r0 + r1) {
            if (outDist != 0)
                *outDist = dist;
            if (outPos != 0) {
                ptmp = &f.tmp;
                f.v.x = 0.0f;
                f.v.y = 0.0f;
                f.v.z = f.local.z;
                pv->w = 1.0f;
                VU0_LQC2(4, pv, 0);
                VU0_SQC2_MEM(4, &f.tmp, 0);
                sceVu0ApplyMatrix(ptmp, pm, ptmp);
                VU0_LQC2(4, ptmp, 0);
                VU0_SQC2_MEM(4, &f.out, 0);
                if (outPos != &f.out) {
                    outPos->x = f.out.x;
                    outPos->y = f.out.y;
                    outPos->z = f.out.z;
                }
            }
            flags = D_00747A2C.unk00;
            if ((unsigned char)((flags >> 5) & 1))
                drawCircleLine(p0, p1, r0 + 1.0f, 0xFFFF0000U);
            return 1;
        }
    }
    flags = D_00747A2C.unk00;
    if ((unsigned char)((flags >> 5) & 1))
        drawCircleLine(p0, p1, r0, 0xFFFFFFFFU);
    return 0;
}
