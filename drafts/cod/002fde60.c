/* sn-2.95.3-136, fp_hazard_rules fdiv,mtc1 */
/* Projects the camera-space origin of m to the screen (0x2FDEBC..0x2FDEDC) and returns -1 when it
 * is behind the camera or outside 0xA0..0xFF60 (0x2FDEF4..0x2FDF20). Otherwise moves pos by scale
 * along the camera-to-pos direction, projects it through the current camera's mtx[4] * mtx[5]
 * (0x2FE014), writes the depth word and the z difference, and returns 0. The frame and the vector
 * code match. Retail passes sp+0x10 to the first call directly (0x2FDE94) and sets s4 to it
 * after the range checks (0x2FDF48); this build sets s2 to it in the prologue, which moves the
 * prologue and loads 0xFEC0 into v1 where retail uses a0 (0x2FDEFC). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/globals.h"


typedef struct ScreenPos {
    int x, y, z, w;
} __attribute__((aligned(16))) ScreenPos;

typedef cVec ViewVec __attribute__((aligned(16)));

typedef union ViewSlot {
    cVec v;
    ScreenPos s;
} __attribute__((aligned(16))) ViewSlot;

extern void sceVu0FTOI4Vector(void *a0, void *a1);
extern void MtxMultiply(void *dst, void *a, void *b);

__attribute__((section(".text.func_002FDE60")))
int func_002FDE60(void *m, cVec *pos, float scale, int *depth, float *dz)
{
    cVec v;
    ViewVec t = { 0.0f, 0.0f, 0.0f, 1.0f };
    ViewSlot a;
    ViewSlot b;
    cVec r;
    float mtx[16] __attribute__((aligned(16)));
    float z;
    float w;
    cVec *tp;
    ViewSlot *bp;

    sceVu0ApplyMatrix(&v, m, &t);
    sceVu0DivVector(&v, &v, v.w);
    sceVu0FTOI4Vector(&a, &v);
    z = (float)a.s.z;
    if (a.s.z < 0) {
        return -1;
    }
    if (a.s.x < 0xA0 || a.s.x > 0xFF60) {
        return -1;
    }
    if (a.s.y < 0xA0 || a.s.y > 0xFF60) {
        return -1;
    }
    VU0_ZERO_VSUB_XYZ_MEM(&t, 0, pos, &D_005CAFF0->eye);
    /* Retail: s4 = &t (0x2FDF48), read at 0x2FDF4C and passed at 0x2FE01C. */
    tp = &t;
    VU0_LQC2(4, tp, 0);
    VU0_SQC2_MEM(4, &v, 0);
    /* Retail: s2 = &b (0x2FDF54), read at 0x2FDFC0 and passed at 0x2FE040. */
    bp = &b;
    cVec_unitOf(&r, &v);
    VU0_LQC2(4, &r, 0);
    VU0_SQC2_MEM(4, &b, 0);
    VU0_LQC2(4, bp, 0);
    VU0_SQC2_MEM(4, &r, 0);
    CVEC_MUL_SCALAR(r, scale);
    VU0_LQC2(4, &r, 0);
    VU0_SQC2_MEM(4, &a, 0);
    VU0_LQC2(4, pos, 0);
    VU0_SQC2_MEM(4, &r, 0);
    CVEC_ADD_TO(r, &a.v);
    VU0_LQC2(4, &r, 0);
    VU0_SQC2_MEM(4, &t, 0);
    MtxMultiply(mtx, D_005CAFF0->mtx[4], D_005CAFF0->mtx[5]);
    sceVu0ApplyMatrix(&a, mtx, tp);
    w = a.v.w;
    sceVu0DivVector(&a, &a, w);
    sceVu0FTOI4Vector(bp, &a);
    if (b.s.z < 0) {
        *depth = 50;
        b.s.z = D_003C3BBC;
    } else {
        *depth = (int)(w * 10.0f) + 50;
    }
    *dz = (float)b.s.z - z;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_002FDE60);
#endif
