/* sn-2.95.3-136 C++ draft for func_002F5020 (c_flags_add -f=-fno-exceptions, fp_hazard_rules
 * fdiv,mtc1). Matches retail (193 insns, 8 relocs) with CVEC_SUB_BOUND and CVEC_COPY_BOUND below,
 * which are proposed for cVec.h (decisions_needed.md) and not there yet. Also waiting on the
 * cNode prototype cleanup: the four callee prototypes are local, MoveNode is a local view of the
 * node, and cNodeFn.h is a side header. */
#include "include_asm.h"

#ifdef NON_MATCHING
extern "C" {
#include "godhand/cNodeFn.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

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

/* d = s; (the copy constructor, whole quadword, with both operands bound first) */
#define CVEC_COPY_BOUND(d, s)                                   \
    {                                                           \
        cVec *d_ = (d);                                         \
        cVec *s_ = (s);                                         \
                                                                \
        VU0_LQC2_SQC2_MEM(4, d_, s_);                           \
    }

/* a - b; (operator- into the return slot, with tmp_ and ret_ bound before the subtraction) */
#define CVEC_SUB_BOUND(a, b)                                    \
    {                                                           \
        cVec *t_ = &tmp_;                                       \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, (a), (b));              \
        VU0_LQC2_SQC2_MEM(4, r_, t_);                           \
    }

/* Moves a node from its start position to its target. On the start frame it records the
 * distance to the target. After the start frame it re-reads the target, takes startFrame from
 * the record, and moves the node: once phaseFrame is set and passed, from its position along the
 * unit direction by baseSpeed plus accel per frame past phaseFrame; otherwise to the target plus
 * the unit direction scaled by the eased distance. The xyz copies out of tmp_ have no self-check
 * in retail, so they aren't operator=. */
__attribute__((section(".text.func_002F5020")))
void func_002F5020(MoveNode *self)
{
    if (self->startFrame == self->frame) {
        cVec goal;
        cVec cur;
        CVEC_TEMPS;

        CVEC_ZERO(goal);
        func_002F4DC8(self, &goal);
        func_002B6310(&cur, self);
        CVEC_SUB_BOUND(&goal, &cur);
        self->dist = capVu0Length(&ret_);
    }
    func_002FBED0(self);
    if (self->startFrame < self->frame) {
        cVec goal;
        cVec delta;
        cVec cur;
        CVEC_TEMPS;
        float t;
        float step;

        CVEC_ZERO(goal);
        func_002F4DC8(self, &goal);
        self->startFrame = self->rec->unk18C;
        CVEC_ZERO(delta);
        func_002B6310(&cur, self);
        CVEC_SUB_BOUND(&goal, &cur);
        delta.x = ret_.x;
        delta.y = ret_.y;
        delta.z = ret_.z;
        {
            /* frame counts are shorts; the ease ratio is a float divide */
            float denom = (float)(self->life - self->startFrame);
            float num = (float)(self->life - self->frame);

            t = num / denom;
        }
        step = self->dist * (1.0f - (1.0f - t) * (1.0f - t));
        CVEC_SUB(&cur, &goal);
        {
            cVec unit;

            cVec_unitOf(&unit, &ret_);
            CVEC_COPY(tmp_, &unit);
            ret_.x = tmp_.x;
            ret_.y = tmp_.y;
            ret_.z = tmp_.z;
            if (self->phaseFrame != 0 && self->phaseFrame < self->frame) {
                /* frames past phaseFrame, as a float for the speed */
                float s = (float)(self->frame - self->phaseFrame) * self->accel
                          + self->baseSpeed;

                CVEC_COPY(unit, &ret_);
                CVEC_MUL_SCALAR(unit, s);
                CVEC_COPY(tmp_, &unit);
                CVEC_ADD_TO(cur, &tmp_);
            } else {
                cVec tmp2;

                CVEC_COPY_BOUND(&tmp2, &ret_);
                CVEC_MUL_SCALAR(tmp2, step);
                CVEC_COPY(unit, &tmp2);
                CVEC_COPY(tmp2, &goal);
                CVEC_ADD_TO(tmp2, &unit);
                CVEC_COPY(tmp_, &tmp2);
                cur.x = tmp_.x;
                cur.y = tmp_.y;
                cur.z = tmp_.z;
            }
        }
        cNode_setLocalTranslation(&self->node, &cur);
    }
}
}
#else
INCLUDE_ASM("asm/nonmatching", func_002F5020);
#endif
