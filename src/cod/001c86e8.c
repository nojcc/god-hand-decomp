/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cEmManage.h"

/* The thrown object these phases run (phase table D_003BDE50); no header type yet. */
typedef struct ThrownObj {
    cGameObj base;
    char unk5B0[0x610 - 0x5B0];
    cVec vel;                           /* 0x610 */
    float life;                         /* 0x620 frames left in flight */
} ThrownObj;

typedef struct LineObjB LineObjB;

extern void func_001C8DD8(char *a0);
extern void LineObjB_checkWaterHit(LineObjB *self);

/* Flight phase: aim along the velocity, spin, fall, and end on a hit or timeout. */
__attribute__((section(".text.func_001C86E8")))
void func_001C86E8(ThrownObj *self)
{
    cVec to;
    cVec from;
    cVec hit;
    int frame[3]; /* 12 bytes at sp+0x60 for cOmBase_childAt's dead store (sw at 0x1C872C) */
    cVec move;
    cVec step;
    float rate;
    cParts *spin;

    rate = cEmManage_GetSpeedRate(&D_005864F0);
    VU0_SQC2_VF0_MEM(&to, 0);
    VU0_LQC2_SQC2_MEM(4, &from, self->base.pos);
    VU0_SQC2_VF0_MEM(&hit, 0);
    spin = (cParts *)cOmBase_childAt((cOmBase *)self, frame, 0);

    switch (self->base.step) {
    case 0:
        {
            float xz;
            FPU_SQRT_S(xz, self->vel.x * self->vel.x + self->vel.z * self->vel.z);
            self->base.rot.x = -capVu0Atan2(self->vel.y, xz);
        }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = 90.0f;
        self->base.step++;
        self->base.rot.z = 0.0f;
    case 1:
        if (spin != 0)
            spin->rot.x += rate * 0.87266463f;
        {
            cVec *pStep = &step; /* load-bearing: removing pStep shifts 10 insns */
            VU0_LQC2_SQC2_MEM(4, &step, &self->vel);
            VU0_VSCALE_XYZ_MEM(&step, 0, rate);
            VU0_LQC2_SQC2_MEM(4, &move, pStep);
            VU0_VADD_XYZ_IP(self->base.pos, 0, &move);
        }
        self->vel.y -= rate * 0.013f;
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.pos->y += 0.3f;
            func_001C8DD8((char *)self);
        } else {
            self->life -= rate;
            if (self->life <= 0.0f)
                func_001C8DD8((char *)self);
            LineObjB_checkWaterHit((LineObjB *)self);
        }
        break;
    }
}
