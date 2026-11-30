/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageGive.h"
#include "godhand/cModelFn.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/rand.h"

typedef struct cOmbe {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageGive *give0;                 /* 0x600 */
    char unk604[4];
    cDamageGive *give1;                 /* 0x608 */
    char unk60C[4];
    int kind;                           /* 0x610 */
    float speedLimit;                   /* 0x614 */
    float unk618;                       /* 0x618 */
    int unk61C;                         /* 0x61C */
    char unk620[4];
    float timer;                        /* 0x624 */
    float unk628;                       /* 0x628 */
    cGameObj *owner;                    /* 0x62C */
} cOmbe;

/* Initializes a thrown cOmbe projectile's velocity, facing, effects, and
 * game-level speed limit. Cases 44 and 45 stay separate around 46/47 so case
 * 42 cross-jumps to case 31 instead of falling through into 46/47. */
__attribute__((section(".text.cOmbe_SetSpeed")))
void cOmbe_SetSpeed(cGameObj *obj, cGameObj *owner, cVec *speed, int type)
{
    cOmbe *self = (cOmbe *)obj;
    cVec *dst = &self->base.unk580;

    if (dst != speed) {
        self->base.unk580.x = speed->x;
        dst->y = speed->y;
        dst->z = speed->z;
    }

    cDamageGive_SetDmgGiveHitVec(self->give0, dst);
    cDamageGive_SetDmgGiveHitVec(self->give1, dst);

    self->base.rot.y = capVu0Atan2(speed->x, speed->z);
    self->owner = owner;
    cModel_calcParts((cModel *)self);

    self->kind = type;
    switch (type) {
    case 0:
    default:
        SetEffect(0xA8, 0x0F, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 2:
        SetEffect(0xB8, 0x04, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 1:
        SetEffect(0xA8, 0x15, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        self->base.unk580.z = 0.05f;
        self->base.rot.y += fRand1_1() * 0.5235988f;
        self->base.rot.y = Adjust_theta(self->base.rot.y);
        break;
    case 3:
        SetEffect(0x58, 0x40, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 11:
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        self->base.unk580.z = 0.2f;
        SetEffect(0xAA, 0x01, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 300.0f;
        break;
    case 12:
        SetEffect(0xAA, 0x09, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 13:
        SetEffect(0xAA, 0x09, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 14:
        SetEffect(0xBC, 0x16, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 15:
        SetEffect(0xBC, 0x18, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 18:
        SetEffect(0x58, 0x8E, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 19:
        SetEffect(0x58, 0x40, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 25:
        SetEffect(0xAE, 0x06, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 31:
        SetEffect(0xC2, 0x0D, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        break;
    case 32:
        SetEffect(0xAE, 0x06, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        break;
    case 23:
        SetEffect(0x6F, 0x03, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->unk618 = 3.0f;
        break;
    case 20:
    case 21:
        SetEffect(0x6F, 0x01, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 22:
        SetEffect(0x6F, 0x0D, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 4:
    case 16:
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, (short)(GetSeqSEBase(owner) + 0x23),
                           (cObj *)self, (cObj *)owner, 0, 0, 0);
    case 24:
        self->unk618 = 3.0f;
        self->unk61C = 10;
        break;
    case 29:
        self->timer = 15.0f;
        break;
    case 17:
        SetEffect(0xBD, 0x02, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 60.0f;
        self->unk628 = 0.013f;
        break;
    case 5:
        SetEffect(0xC8, 0x01, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 6:
        SetEffect(0xC8, 0x05, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 7:
        SetEffect(0xC8, 0x06, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 8:
        SetEffect(0xC8, 0x08, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 9:
        SetEffect(0xC8, 0x07, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 10:
        SetEffect(0xC8, 0x02, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        break;
    case 30:
        SetEffect(0xC2, 0x03, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 90.0f;
        break;
    case 26:
    case 27:
        SetEffect(0x00, 0x3C, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        self->base.unk580.z = 0.3f;
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        break;
    case 28:
        SetEffect(0x00, 0x37, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        self->base.unk580.z = 0.3f;
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        break;
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        self->timer = 0.0f;
        break;
    case 41:
    case 43:
        SetEffect(0x00, 0x37, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        break;
    case 42:
        SetEffect(0x00, 0x3C, (cObj *)self, 0, 0, EFFECT_FOLLOW_OWNER);
        self->timer = 150.0f;
        break;
    case 44:
        self->unk618 = 3.0f;
        self->unk61C = 20;
        self->timer = 150.0f;
        break;
    case 46:
    case 47:
        self->timer = 150.0f;
        break;
    case 45:
        self->unk618 = 3.0f;
        self->unk61C = 20;
        self->timer = 150.0f;
        break;
    }

    switch (cCoreSave_getGameLevel(&D_00569B70)) {
    case 1:
    default:
        self->speedLimit = 150.0f;
        break;
    case 2:
        self->speedLimit = 210.0f;
        break;
    case 3:
        self->speedLimit = 270.0f;
        break;
    case 4:
        self->speedLimit = 270.0f;
        break;
    case 5:
        self->speedLimit = 360.0f;
        break;
    }

    if (self->give1 != 0) {
        self->give1->unk38 = (int)owner;
    }
}
