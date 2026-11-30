/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cNodeFn.h"
#include "godhand/cVec.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

extern void func_00300E30(void *self, cNode *node);
extern void func_002B6310(cVec *out, cNode *node);

typedef struct Frame304 {
    float mtx[16];  /* 0x00 */
    cVec v40;       /* 0x40 */
    cVec v50;       /* 0x50 */
    cVec v60;       /* 0x60 */
    cVec v70;       /* 0x70 */
    cVec v80;       /* 0x80 */
} Frame304;

/* Places node at a random point on a circle of radius cfg 0x248 (cfg is the
 * word at self 0x100) around the point func_002B6310 gives for it, then sets
 * node 0x124..0x12C to that direction with y set to cfg 0x98, normalised
 * (zero for a zero length) and scaled by cfg 0xA0 and cfg 0x24C. */
__attribute__((section(".text.func_00304F80")))
void func_00304F80(void *self, cNode *node)
{
    Frame304 f;
    float r;
    cVec *p40;                  /* &f.v40 at each use instead: 7 words differ */
    cVec *p70;                  /* &f.v70 at each use instead: 10 words differ */
    char *cfg;
    float len;
    float s;

    func_00300E30(self, node);
    r = *(float *)(*(char **)((char *)self + 0x100) + 0x248);
    MtxInitRotY(f.mtx, fRand1_1() * 3.1415927f);

    p40 = &f.v40;
    f.v40.z = r;
    f.v40.x = 0.0f;
    f.v40.y = 0.0f;
    p40->w = 1.0f;
    sceVu0ApplyMatrix(p40, f.mtx, p40);

        func_002B6310(&f.v60, node);
    p70 = &f.v70;
    VU0_LQC2(4, p40, 0);
    VU0_SQC2_MEM(4, &f.v70, 0);
    VU0_VADD_XYZ_IP(&f.v70, 0, &f.v60);
    VU0_LQC2(4, p70, 0);
    VU0_SQC2_MEM(4, &f.v50, 0);
    cNode_setLocalTranslation(node, &f.v50);

    f.v40.y = *(float *)(*(char **)((char *)self + 0x100) + 0x98);
    VU0_SQC2_VF0_MEM(&f.v80, 0);
    len = Tramp_001F7DF8_00101E28(p40);
    if (len > 0.0f) {
        float inv = 1.0f / len;
        f.v80.w = f.v40.w;
        f.v80.x = f.v40.x * inv;
        f.v80.y = f.v40.y * inv;
        f.v80.z = f.v40.z * inv;
    }
    VU0_LQC2(4, &f.v80, 0);
    VU0_SQC2_MEM(4, &f.v70, 0);

    cfg = *(char **)((char *)self + 0x100);
    s = *(float *)(cfg + 0xA0);
    VU0_LQC2(4, p70, 0);
    VU0_SQC2_MEM(4, &f.v80, 0);
    VU0_VSCALE_XYZ_MEM(&f.v80, 0, s);
    VU0_LQC2(4, &f.v80, 0);
    VU0_SQC2_MEM(4, &f.v60, 0);

    s = *(float *)(cfg + 0x24C);
    VU0_LQC2(4, &f.v60, 0);
    VU0_SQC2_MEM(4, &f.v80, 0);
    VU0_VSCALE_XYZ_MEM(&f.v80, 0, s);
    VU0_LQC2(4, &f.v80, 0);
    VU0_SQC2_MEM(4, &f.v50, 0);

    *(float *)((char *)node + 0x124) = f.v50.x;
    *(float *)((char *)node + 0x128) = f.v50.y;
    *(float *)((char *)node + 0x12C) = f.v50.z;
}
