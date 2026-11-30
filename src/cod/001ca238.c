/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cDamageGive.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/cVec.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/fpu.h"
#include "godhand/effectPos.h"

extern void func_00292F70(cEmManage *self, cVec *pos);
extern void KillEffect(void *owner, int id, int mode);

#define THROW_KIND_BIG     0x37E     /* actorId of the weapon with the big trail */
#define THROW_KIND_QUIET   0x3AE     /* actorId of the weapon that keeps its trail at the burst */
#define THROW_LIFE         90.0f
#define THROW_BURST_WAIT   30
#define THROW_HIT_KIND     0x37
#define THROW_HIT_TIME     10
#define THROW_HIT_RADIUS   0.3f
#define THROW_LINE_KIND    7
#define THROW_LINE_MASK    0x534

/* Retail stores the pair through one load of the give pointer, as an inline setter does. */
static inline void cDamageGive_setParam(cDamageGive *give, int unk40, int unk44)
{
    give->unk44 = unk44;
    give->unk40 = unk40;
}

/* Thrown weapon steps: aim along vel and start the trail (0), fly, stop at a
 * wall and hit (1), burst (2), then wait out the burst and end (3). The
 * rotation is the 0x100 vector cOmBase calls posPrev. */
__attribute__((section(".text.func_001CA238")))
void func_001CA238(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec to;
    cVec from;
    cVec hit;
    cVec step;
    cVec tmp_;

    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    switch (self->base.step) {
    case 0:
        if (self->base.actorId == THROW_KIND_BIG) {
            SetEffect(0xBD, 0x1F, (cObj *)self, 0, 8, (cObj *)-1);
        } else {
            SetEffect(0x58, 0x51, (cObj *)self, 0, 8, (cObj *)-1);
            SetEffect(0x58, 0x53, (cObj *)self, 0, 8, (cObj *)-1);
        }
        { float len; FPU_SQRT_S(len, self->vel.x * self->vel.x + self->vel.z * self->vel.z); self->base.rot.x = -capVu0Atan2(self->vel.y, len); }
        self->base.rot.y = capVu0Atan2(self->vel.x, self->vel.z);
        self->life = THROW_LIFE;
        self->base.unk531 = 2;
        self->base.step++;
        self->base.rot.z = 0.0f;
        /* fall through */
    case 1:
        { cVec *t_ = &tmp_; VU0_LQC2(4, &self->vel, 0); VU0_SQC2_MEM(4, &tmp_, 0); VU0_VSCALE_XYZ_MEM(&tmp_, 0, rate); VU0_LQC2(4, t_, 0); VU0_SQC2_MEM(4, &step, 0); }
        CVEC_ADD_TO(*self->base.pos, &step);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, THROW_LINE_KIND, THROW_LINE_MASK, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.step = 2;
        }
        func_001FD988((cDamageUnit *)(*(cDamageGive **)((char *)self + 0x650)), 1);
        (*(cDamageGive **)((char *)self + 0x650))->kind = THROW_HIT_KIND;
        (*(cDamageGive **)((char *)self + 0x650))->power = THROW_HIT_TIME;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)(*(cDamageGive **)((char *)self + 0x650)), 1);
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)(*(cDamageGive **)((char *)self + 0x650)), (*(int *)((char *)self + 0x654)), THROW_HIT_RADIUS);
        cDamageGive_setParam((*(cDamageGive **)((char *)self + 0x650)), 0, 0xFF);
        cDamageGive_SetDmgGiveHitVec((*(cDamageGive **)((char *)self + 0x650)), &self->vel);
        func_00292F70(&D_005864F0, self->base.pos);
        self->life -= rate;
        if (self->life <= 0.0f)
            self->base.step = 2;
        break;
    case 2:
        if (self->base.actorId != THROW_KIND_QUIET)
            KillEffect(self, 8, 2);
        SetEffectPos(0x58, 0x52, 0, self->base.pos, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x101, (cObj *)self, 0, 0, 0, 0);
        self->base.unk568 = THROW_BURST_WAIT;
        self->base.step++;
        /* fall through */
    case 3:
        if (--self->base.unk568 <= 0) {
            self->base.mode = 1;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}
