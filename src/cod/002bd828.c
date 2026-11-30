/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

typedef struct FrameBD {
    cCollisionSolidBoxWorld boxA;   /* 0x00..0x5F */
    cCollisionSolidBoxWorld boxB;   /* 0x60..0xBF */
    cVec vC0;                       /* 0xC0 */
    cVec vD0;                       /* 0xD0 */
    cVec vE0;                       /* 0xE0 */
    cVec vF0;                       /* 0xF0 */
    float reach;                    /* 0x100 */
} FrameBD;

__attribute__((section(".text.func_002BD828")))
int func_002BD828(void *mtxA, cVec *sizeA, void *mtxB, cVec *sizeB)
{
    FrameBD f;
    cVec *pC0;
    cVec *pE0;
    cVec *pD0;
    cVec *pF0;
    cCollisionSolidBoxWorld *pBoxB;

    CVEC_ZERO(f.boxA.center);
    CVEC_ZERO(f.boxA.size);
    CVEC_ZERO(f.boxB.center);
    CVEC_ZERO(f.boxB.size);

    pC0 = &f.vC0;
    pE0 = &f.vE0;
    f.vC0.y = sizeA->y * 0.5f;
    f.vC0.x = 0.0f;
    f.vC0.z = 0.0f;
    pC0->w = 1.0f;
    VU0_LQC2(4, pC0, 0);
    VU0_SQC2_MEM(4, &f.vE0, 0);
    sceVu0ApplyMatrix(pE0, mtxA, pE0);
    VU0_LQC2(4, pE0, 0);
    VU0_SQC2_MEM(4, &f.vD0, 0);
    pD0 = &f.vD0;
    if (&f.boxA.center != pD0) {
        f.boxA.center.x = f.vD0.x;
        f.boxA.center.y = f.vD0.y;
        f.boxA.center.z = f.vD0.z;
    }

    MtxCopy(f.boxA.axis, mtxA);
    VU0_LQC2(4, sizeA, 0);
    VU0_SQC2_MEM(4, &f.vE0, 0);
    VU0_VSCALE_XYZ_MEM(&f.vE0, 0, 0.5f);
    VU0_LQC2(4, pE0, 0);
    VU0_SQC2_MEM(4, &f.vD0, 0);
    pF0 = &f.vF0;
    f.boxA.size.x = f.vD0.x;
    f.boxA.size.y = f.vD0.y;
    f.boxA.size.z = f.vD0.z;

    f.vD0.y = sizeB->y * 0.5f;
    f.vD0.x = 0.0f;
    f.vD0.z = 0.0f;
    pD0->w = 1.0f;
    VU0_LQC2(4, pD0, 0);
    VU0_SQC2_MEM(4, &f.vF0, 0);
    sceVu0ApplyMatrix(pF0, mtxB, pF0);
    VU0_LQC2(4, pF0, 0);
    VU0_SQC2_MEM(4, &f.vE0, 0);
    pBoxB = &f.boxB;
    f.boxB.center.x = f.vE0.x;
    f.boxB.center.y = f.vE0.y;
    f.boxB.center.z = f.vE0.z;

    MtxCopy(f.boxB.axis, mtxB);
    VU0_LQC2(4, sizeB, 0);
    VU0_SQC2_MEM(4, &f.vF0, 0);
    VU0_VSCALE_XYZ_MEM(&f.vF0, 0, 0.5f);
    VU0_LQC2(4, pF0, 0);
    VU0_SQC2_MEM(4, &f.vE0, 0);
    f.boxB.size.x = f.vE0.x;
    f.boxB.size.y = f.vE0.y;
    f.boxB.size.z = f.vE0.z;

    return func_00136A88(&f.boxA, pBoxB, &f.reach);
}
