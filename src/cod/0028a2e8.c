/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00Fn.h"
#include "godhand/cEmManage.h"
#include "godhand/cModel.h"
#include "godhand/cOmBase.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/vu0.h"

typedef struct cDamageHit {
    char unk00[0x34];
    cOmBase *attacker;
    char unk38[0x4C - 0x38];
    int dmg;
    char unk50[0x60 - 0x50];
    unsigned int flags;
} cDamageHit;

__attribute__((section(".text.func_0028A2E8")))
void func_0028A2E8(cEm00 *self)
{
    cDamageHit *take;
    int hp;
    cParts *part;

    if (self->hp <= 0)
        return;
    take = *(cDamageHit **)((char *)self + 0x670);
    if (take == 0)
        return;
    {
        long f = (unsigned int)take->flags;
        if (!(f & 1))
            return;
    }
    if (*(float *)((char *)self + 0x54C) > 0.0f)
        return;
    if (take->attacker != 0 && *(unsigned short *)((char *)take->attacker + 0x2FE) == 0x100) {
        cVec pos;
        VU0_LQC2(4, self->pos, 0);
        VU0_SQC2_MEM(4, &pos, 0);
        if (func_00291010(&D_005864F0, &pos, self->rot.y, 10.0f, 3.1415927f, 0, 1, 0) == 0) {
            *(unsigned int *)((char *)self + 0x15A0) |= 0x40;
        }
    }
    hp = self->hp;
    hp -= (*(cDamageHit **)((char *)self + 0x670))->dmg * 5;
    if (hp <= 0)
        hp = 0;
    if (hp >= self->hpMax)
        self->hp = self->hpMax;
    else
        self->hp = hp;
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 10, (cObj *)self, 0, 0, 0, 0);
    {
        int frame[3];
        part = (cParts *)cOmBase_childAt((cOmBase *)self, frame, 4);
    }
    if (part != 0) {
        SetEffectPos(0x58, 0x10, 0, part->pos, 1.0f, -1);
    }
    *(float *)((char *)self + 0x54C) = 3.0f;
    if (hp <= 0) {
        self->mode = 2;
        self->phase = 0;
        self->step = 0;
        self->stepArg = 0;
    } else {
        self->mode = 1;
        self->phase = 0;
        self->step = 0;
        self->stepArg = 0;
    }
}
