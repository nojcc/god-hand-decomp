/* sn-2.95.3-136 C++ draft for func_002F5020. */
#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/cNodeFn.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void func_002F4DC8(void *self, cVec *dst);
extern void func_002B6310(cVec *out, void *self);
extern void func_002FBED0(void *self);
extern float capVu0Length(void *v);

typedef struct MoveRec {
    char unk000[0x18C];
    unsigned char unk18C;       /* 0x18C */
} MoveRec;

typedef struct MoveNode {
    cNode node;                 /* 0x000 */
    char unk0F4[0x110 - 0x0F4];
    MoveRec *rec;               /* 0x110 */
    char unk114[0x22E - 0x114];
    short frame;                /* 0x22E */
    char unk230[0x238 - 0x230];
    short life;                 /* 0x238 */
    char unk23A[0x2B0 - 0x23A];
    float dist;                 /* 0x2B0 */
    float accel;                /* 0x2B4 */
    float baseSpeed;            /* 0x2B8 */
    short startFrame;           /* 0x2BC */
    unsigned char phaseFrame;   /* 0x2BE */
} MoveNode;

static __inline__ void vec_copy(cVec *dst, const cVec *src)
{
    VU0_LQC2_SQC2_MEM(4, dst, src);
}

/* Tracks a node from its start position to its target along a quadratic ease,
 * switching to linear acceleration once phaseFrame is passed. Steering: SN C++
 * block scoping overlaps the two if-blocks' vector slots (C is 196 vs 193
 * words, -0x100 vs -0xD0 frame); binding t_ and d_ before each subtraction
 * matches retail's pre-vsub addiu order (7 differing insns without each). */
__attribute__((section(".text.func_002F5020")))
void func_002F5020(MoveNode *self)
{
    if (self->startFrame == self->frame) {
        cVec goal;
        cVec cur;
        cVec diff;
        cVec tmp;

        cVec_zero(&goal);
        func_002F4DC8(self, &goal);
        func_002B6310(&cur, self);
        {
            cVec *t_ = &tmp;
            cVec *d_ = &diff;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &goal, &cur);
            vec_copy(&diff, t_);
            self->dist = capVu0Length(d_);
        }
    }
    func_002FBED0(self);
    if (self->startFrame < self->frame) {
        cVec goal;
        cVec delta;
        cVec cur;
        cVec dir;
        cVec work;
        cVec unit;
        cVec tmp2;
        float t;
        float step;

        cVec_zero(&goal);
        func_002F4DC8(self, &goal);
        self->startFrame = self->rec->unk18C;
        cVec_zero(&delta);
        func_002B6310(&cur, self);
        {
            cVec *t_ = &work;
            cVec *d_ = &dir;

            VU0_ZERO_VSUB_XYZ_MEM(&work, 0, &goal, &cur);
            vec_copy(d_, t_);
        }
        delta.x = dir.x;
        delta.y = dir.y;
        delta.z = dir.z;
        {
            float denom = (float)(self->life - self->startFrame);
            float num = (float)(self->life - self->frame);

            t = num / denom;
        }
        step = self->dist * (1.0f - (1.0f - t) * (1.0f - t));
        VU0_ZERO_VSUB_XYZ_MEM(&work, 0, &cur, &goal);
        vec_copy(&dir, &work);
        cVec_unitOf(&unit, &dir);
        vec_copy(&work, &unit);
        dir.x = work.x;
        dir.y = work.y;
        dir.z = work.z;
        if (self->phaseFrame != 0 && self->phaseFrame < self->frame) {
            float s = (float)(self->frame - self->phaseFrame) * self->accel + self->baseSpeed;

            vec_copy(&unit, &dir);
            VU0_VSCALE_XYZ_MEM(&unit, 0, s);
            vec_copy(&work, &unit);
            VU0_VADD_XYZ_IP(&cur, 0, &work);
        } else {
            vec_copy(&tmp2, &dir);
            VU0_VSCALE_XYZ_MEM(&tmp2, 0, step);
            vec_copy(&unit, &tmp2);
            vec_copy(&tmp2, &goal);
            VU0_VADD_XYZ_IP(&tmp2, 0, &unit);
            vec_copy(&work, &tmp2);
            cur.x = work.x;
            cur.y = work.y;
            cur.z = work.z;
        }
        cNode_setLocalTranslation(&self->node, &cur);
    }
}
}
#else
INCLUDE_ASM("asm/nonmatching", func_002F5020);
#endif
