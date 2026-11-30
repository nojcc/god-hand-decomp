/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/angle.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cEmManage.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

typedef struct cOmBreakDebris {
    cVec pos;                           /* 0x00 */
    cVec rot;                           /* 0x10 */
    cVec vel;                           /* 0x20 */
    cVec spin;                          /* 0x30 */
    cVec scale;                         /* 0x40 */
    float *mtx;                         /* 0x50 */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 */
    char unk5C[4];
} cOmBreakDebris;                       /* 0x60 */

#define DEBRIS_ROT_OFF ((int)&((cOmBreakDebris *)0)->rot)

typedef struct cOmBreakDyn {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x24];
    cDamageUnit *bodyHit;               /* 0x604 */
    cOmBreakDebris *debris;             /* 0x608 */
    signed char debrisCount;            /* 0x60C */
    char unk60D;
    short timer;                        /* 0x60E */
} cOmBreakDyn;

extern void func_001C3540(cOmBreakDyn *self);
extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void CopyVec3ToField30_147C40(void *mtx, void *src);
extern int GetField_54_173900(void *a0);

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

static __inline__ void vec_add_ip(cVec *dst, const cVec *rhs)
{
    VU0_VADD_XYZ_IP(dst, 0, rhs);
}

static __inline__ void debris_update(cOmBreakDebris *rec, float minVelY)
{
    if (GetField_54_173900(rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));

        vec_scale_to(&step, &rec->vel, rate);
        vec_add_ip(&rec->pos, &step);

        vec_scale_to(&step, &rec->spin, rate);
        {
            cVec *rot = &rec->rot;

            VU0_VADD_XYZ_IP(rec, DEBRIS_ROT_OFF, &step);
            Adjust_theta_vec(rot);
        }
        {
            float mtx[16] __attribute__((aligned(16)));

            MtxInitRotVec(mtx, &rec->rot, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos);
            MtxMulScaleVec(mtx, mtx, &rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < minVelY) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Breakable object phase machine (phases 0..3) and dynamic debris update: call
 * vtable break hooks 22 and 24, scatter parts, flash bodyHit, wait 30 frames
 * (phase 1), fade tint.w over 15 frames (phase 2), enter mode 3 (phase 3), and
 * step active debris. */
__attribute__((section(".text.func_001C2DA0")))
void func_001C2DA0(cOmBreakDyn *self)
{
    int i;

    switch (self->base.phase) {
    case 0:
        CVCALL_FN(&self->base, 22, void (*)(void *))(CVCALL_THIS(&self->base, 22));
        CVCALL_FN(&self->base, 24, void (*)(void *))(CVCALL_THIS(&self->base, 24));
        func_001C3540(self);
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollFlashActive(self->bodyHit, 1, 4);
        }
        self->base.phase = 1;
        self->timer = 30;
        self->base.step = 0;
        self->base.stepArg = 0;
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2:
        self->timer--;
        self->base.tint.w = (float)self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 3;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 3:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }

    for (i = 0; i < self->debrisCount && i < self->base.partNum; i++) {
        debris_update(&self->debris[i], -1000.0f);
    }
}
