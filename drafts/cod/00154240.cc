/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1.
 * NON_MATCHING func_00154240: retail's first div.s (0x1542E0) has no pad nops and the other six
 * have two; fdiv pads all seven, and no fp_hazard_rules value pads only six. The eye-direction
 * normalize keeps &d and &d2 in $a2 and $s0 and passes them to Tramp_001F7DF8_00101E28 with
 * daddu (0x1547A8, 0x15482C); ours forms them with addiu at each call. The cWorldLight reads at
 * 0x16210..0x16218 are scheduled apart from retail's (0x1548D0..0x1548E8) because
 * cWorldLight.h:184 leaves them unnamed. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModel.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/gameWork.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/globals.h"
#include "godhand/cWorldLight.h"

typedef struct NodeLightVec3 {
    float x, y, z;
} NodeLightVec3;
/* 16-byte aligned views: SN copies a 12-byte struct with ld/sd only from a source it knows is
 * 8-aligned (retail 0x15488C, 0x154948); cVec itself has no alignment (cVecType.h:7). */
typedef NodeLightVec3 NodeLightVec3A __attribute__((aligned(16)));
typedef cVec NodeLightVec __attribute__((aligned(16)));

/* One of the two 0xD0 light blocks in cModelNode.unk160, picked by frame parity (0x154298). */
typedef struct NodeLight {
    char unk00[0x10];
    float nlight[4][4];                 /* 0x10 func_002D8008 sets [3][3] to 1 (00156488.c:66) */
    float lcolor[4][4];                 /* 0x50 row 3 is ambient * colour (00156488.c:67-72) */
    NodeLightVec3A dir;                 /* 0x90 */
    char unk9C[0x14];
    short alpha;                        /* 0xB0 cMeshInfo.alpha (0x1548C4) */
    char unkB2[0xE];
    float uv[4];                        /* 0xC0 cModelNode.uvScroll, 0, 1 (0x15471C) */
} __attribute__((aligned(16))) NodeLight;

extern cWorldLight D_00604700;
extern cVec D_0061A900;
extern float D_003BD880[];

extern void func_002D7E50(void *light, void *model, void *nlight, void *lcolor, void *pos,
                          void *color, unsigned char owner);
extern void func_002D8008(void *a0, float *a1, float *a2, int a3, float *a4);
extern void func_002D8070(void *light, void *nlight, void *dst, float f);
extern void sceVu0MulVector(void *a0, void *a1, void *a2);

/* cWorldLight 0x16210..0x16218, three floats averaged at 0x15490C; unnamed in unk16200
 * (cWorldLight.h:184). */
#define WORLDLIGHT_LEVEL(w, i) (*(float *)&(w)->unk16200[0x10 + (i) * 4])
/* cMeshInfo 0x59, past its last named field alpha at 0x58 (cModel.h:90). */
#define MESHINFO_59(i) (((unsigned char *)(i))[0x59])
/* GameWork 0x608, inside pad601 (gameWork.h:107). */
#define GW_608(g) (*(int *)&(g)->pad601[7])

static __inline__ void copy4(float *d, const float *s)
{
    const float *src;
    int i;

    for (i = 3, src = s; i != -1; i--) {
        *d++ = *src++;
    }
}

static __inline__ NodeLightVec cModelNode_uv(cModelNode *node)
{
    NodeLightVec v;

    v.x = node->uvScroll[0];
    v.y = node->uvScroll[1];
    v.z = 0.0f;
    v.w = 1.0f;
    return v;
}

/* The parameter types carry the alignment: through a cast the copy is ldl/ldr, retail ld
 * (0x154948). */
static __inline__ void NodeLight_setDir(NodeLightVec3A *d, const NodeLightVec *s)
{
    __builtin_memcpy(d, s, sizeof(*d));
}

/* Fill node's light block for this frame from model's tint and alpha. Lights come from
 * D_00604700 unless dispFlags 0x800000 (flat: D_003BD880/D_003BD890) or tag 0x20000000
 * (ambient only); objFlags 0x800000 lights at the model position only, 0x80000 replaces
 * the ambient row with D_003BD870. A blending node at full alpha aims dir from the camera eye,
 * a CMODEL_NODE_SPECIAL node takes the eye itself, and any other node without dispFlags 0x10000
 * takes its uv scroll. objFlags 0x2000 then copies D_004A6940 over dir; dispFlags 0x200000 or
 * D_00747A2C bit 0x1000 clears the packet colour, otherwise func_002D8070 sets it. */
__attribute__((section(".text.func_00154240")))
void func_00154240(cModel *model, cModelNode *node)
{
    GameWork *gw;
    unsigned int parity;
    NodeLight *blk;
    NodeLightVec color;

    gw = &D_007474A0;
    parity = gw->frame & 1;
    if (node->dispFlags & CMODEL_NODE_HIDE) {
        return;
    }
    /* cModel.h:103 leaves 0x160..0x37F as bytes. */
    blk = (NodeLight *)&node->unk160[parity * sizeof(NodeLight)];
    CVEC_ZERO(color);
    color.x = model->tint.x * node->color[0];
    color.y = model->tint.y * node->color[1];
    color.z = model->tint.z * node->color[2];
    color.w = model->tint.w * node->alpha * (model->alphaA / 255.0f) *
              (model->alphaB / 255.0f) * (model->alphaC / 255.0f);
    if (node->dispFlags & 0x800000) {
        copy4(blk->nlight[3], &color.x);
        copy4(blk->lcolor[0], D_003BD880);
        copy4(blk->lcolor[1], D_003BD880);
        copy4(blk->lcolor[2], D_003BD880);
        copy4(blk->lcolor[3], D_003BD890);
        copy4(blk->nlight[0], D_003BD880);
        copy4(blk->nlight[1], D_003BD880);
        copy4(blk->nlight[2], D_003BD880);
    } else if (node->tag & 0x20000000) {
        copy4(blk->nlight[3], &color.x);
        copy4(blk->lcolor[0], D_003BD880);
        copy4(blk->lcolor[1], D_003BD880);
        copy4(blk->lcolor[2], D_003BD880);
        sceVu0MulVector(blk->lcolor[3], D_00604700.v30, &color);
        copy4(blk->nlight[0], D_003BD880);
        copy4(blk->nlight[1], D_003BD880);
        copy4(blk->nlight[2], D_003BD880);
    } else if (model->objFlags & 0x800000) {
        NodeLightVec pos;

        CVEC_COPY(pos, model->pos);
        /* func_002D8008 types its unused fourth parameter int (00156488.c:60). */
        func_002D8008(&D_00604700, blk->nlight[0], blk->lcolor[0], (int)&pos, &color.x);
    } else {
        func_002D7E50(&D_00604700, model, blk->nlight[0], blk->lcolor[0], model->pos, &color,
                      model->lightOwner);
    }
    if (model->objFlags & 0x80000) {
        copy4(blk->lcolor[3], D_003BD870);
    }
    if ((node->dispFlags & CMODEL_NODE_ALPHA) && color.w == 1.0f) {
        NodeLightVec uv = cModelNode_uv(node);

        copy4(blk->uv, &uv.x);
        {
            NodeLightVec dir2;
            NodeLightVec d2;
            NodeLightVec dir;
            NodeLightVec d;
            NodeLightVec r;

            VU0_ZERO_VSUB_XYZ_MEM(&r, 0, &D_005CAFF0->eye, model->pos);
            VU0_LQC2_SQC2_MEM(4, &d, &r);
            cVec_unitOf(&r, &d);
            VU0_LQC2_SQC2_MEM(4, &dir, &r);
            VU0_ZERO_VSUB_XYZ_MEM(&r, 0, &dir, &D_0061A900);
            VU0_LQC2_SQC2_MEM(4, &d2, &r);
            cVec_unitOf(&r, &d2);
            VU0_LQC2_SQC2_MEM(4, &dir2, &r);
            __builtin_memcpy(&blk->dir, &dir2, sizeof(blk->dir));
        }
        blk->alpha = node->info->alpha;
        blk->lcolor[3][3] *= 2.0f * MESHINFO_59(node->info) / 15.0f * 0.5f *
                             ((WORLDLIGHT_LEVEL(&D_00604700, 0) +
                               WORLDLIGHT_LEVEL(&D_00604700, 1) +
                               WORLDLIGHT_LEVEL(&D_00604700, 2)) / 3.0f);
    } else if ((node->dispFlags & CMODEL_NODE_SPECIAL) && GW_608(gw) != 0) {
        /* cCamera.eye is a cVec (cCamera.h:48); retail reads it with ld (0x154948). */
        NodeLight_setDir(&blk->dir, (NodeLightVec *)&D_005CAFF0->eye);
    } else if (!(node->dispFlags & 0x10000)) {
        NodeLightVec uv = cModelNode_uv(node);

        copy4(blk->uv, &uv.x);
    }
    if (model->objFlags & 0x2000) {
        func_0030A548(&blk->dir, D_004A6940);
    }
    if ((node->dispFlags & 0x200000) || (D_00747A2C.unk00 & 0x1000)) {
        /* packet[] is char * (cModel.h:269); each starts with a cModelPktHead (cModel.h:141). */
        ((cModelPktHead *)model->packet[parity])->color = 0;
        blk->nlight[1][3] = 255.0f;
    } else {
        func_002D8070(&D_00604700, blk->nlight[0],
                      &((cModelPktHead *)model->packet[parity])->color, model->id * 0.1f);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00154240);
#endif

}
