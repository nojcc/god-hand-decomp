/* sn-2.95.3-136 (C++ unit, -fno-exceptions), extern_jtbl D_00432830 D_00432970. NON_MATCHING
 *
 * func_0020E480. Still differs from retail:
 * - the frame is 0xB0; retail's is 0xC0 (0x20E480);
 * - retail's kind 0x1E arm keeps its own step store and return (0x20E514..0x20E520), and the
 *   kind 0x22, 0x23, 0x2C/0x24 and second-switch 0x2C arms jump into it; here it jumps to a
 *   later copy. Arms 0x25, 0x28 and 0x1C (hp <= 0) and the second switch's repeated test
 *   (0x20EDE0..0x20EE30) merge with other arms here and don't in retail;
 * - retail copies Turn_dest's result to $f1 and negates from it (0x20E9A8, 0x20E9C4);
 * - blocks A and B load partNum and set the matrix pointer in another order (0x20E884,
 *   0x20E8C0), and block A's vector sits at sp+0x50 (0x20E8E4);
 * - the emNo tests of kinds 0x33/0x35 (0x20EC60..0x20ECD0) branch in another order.
 */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* 000000.c:1503 defines it with no parameter; retail passes self ($a0, 0x20ECD8). */
extern int ReturnZero_20D138(void *self);
extern int func_0020CD00(cEm00 *self);
extern int func_0020D398(cEm00 *self);
extern void func_0026A338(char *o);
extern void func_0028ED28(void *a0, int d);
extern int Obj0000_Get_Field_5FC_NE_Zero_12C748(char *a0);

static __inline__ void Em_restoreCounterVital(cEm00 *self)
{
    int cv = self->counterVital;
    if (cv >= self->hpMax) {
        self->hp = self->hpMax;
    } else {
        self->hp = cv;
    }
}

__attribute__((section(".text.func_0020E480")))
int func_0020E480(cEm00 *self)
{
    cGameObj *player;
    cGameObj *attacker;
    cDamageTake *take;

    player = Getplayer();
    {
        float *pos = &self->pos->x;

        attacker = self->take->attacker;
        Turn_dest(pos, self->rot.y, &Getplayer()->pos->x, 3.1415927f);
    }
    take = self->take;
    if (take->kind == 0x1E) {
        if (self->hp > 0)
            cEm00_setState(self, 1, 5, 0);
        else
            cEm00_setState(self, 2, 2, 0);
        return 1;
    } else if (take->kind == 0x1F) {
        cEm00_setState(self, 1, 0xB, 0);
        return 1;
    } else if (take->kind == 0x21) {
        cEm00_setState(self, 1, 0x13, 0);
        return 1;
    } else if (take->kind == 0x20) {
        cEm00_setState(self, 1, 0xB, 1);
        return 1;
    } else if (take->kind == 0x22) {
        func_0026A338((char *)self);
        if (self->hp <= 0)
            self->hp = 1;
        return 1;
    } else if (take->kind == 0x23) {
        if (irand() & 1) {
            cEm00_setState(self, 1, 0, 1);
            return 1;
        } else {
            cEm00_setState(self, 1, 1, 1);
            return 1;
        }
        self->step = 0;
        return 1;
    } else if (take->kind == 0x25) {
        if (self->hp > 0) {
            self->stepArg = 1;
            self->phase = 0xB;
            self->mode = 1;
        } else {
            self->stepArg = 0;
            self->phase = 2;
            self->mode = 2;
        }
        self->step = 0;
        return 1;
    } else if (take->kind == 0x26) {
        cEm00_setState(self, 1, 0xB, 1);
        return 1;
    } else if (take->kind == 0x28) {
        func_0028ED28(self, 999);
        if (self->hp <= 0) {
            if (self->counterVital < 2) {
                cEm00_setState(self, 1, 3, 0);
                return 1;
            }
            self->hp = 1;
        }
        cEm00_setState(self, 1, 1, 1);
        return 1;
    } else if (take->kind == 0x1C) {
        self->hitFlash = 15.0f;
        if (self->hp > 0) {
            self->mode = 1;
            self->stepArg = 2;
            self->phase = 8;
        } else {
            self->stepArg = 0;
            self->phase = 2;
            self->mode = 2;
        }
        self->step = 0;
        return 1;
    } else if (take->kind == 0x1D) {
        cEm00_setState(self, 1, 4, 0);
        return 1;
    } else if (take->kind == 0x27) {
        cEm00_setState(self, 1, 3, 0);
        return 1;
    } else if (take->kind == 0x2C || take->kind == 0x24) {
        self->hitPowerSum = 0;
        self->hitFlash = 3.0f;
        if (irand() & 1) {
            cEm00_setState(self, 1, 0, 1);
            return 1;
        } else {
            cEm00_setState(self, 1, 1, 1);
            return 1;
        }
        self->step = 0;
        return 1;
    } else {
        unsigned int flags = self->emFlags;

        if ((flags & 0x800000) && self->hp > 0 && D_005CB010 == 0) {
            func_0026A338((char *)self);
            return 1;
        }
        if (self->seqFlags & 8) {
            if (self->hp > 0) {
                func_0026A338((char *)self);
                return 1;
            }
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        if (self->hp <= 0) {
            cEm00_setState(self, 2, 2, 0);
            return 1;
        }
        if ((self->seqFlags & 0x24) || (flags & 0x20)) {
            func_0026A338((char *)self);
            return 1;
        }
        if (flags & 0x2000) {
            if (D_005CB010 != 0 || Obj0000_Get_Field_5FC_NE_Zero_12C748((char *)player) != 0) {
                int frame[1];
                cGameObj *part;

                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 1, (cObj *)self, 0, 0, 0, 0);
                self->unk1740 = 60.0f;
                part = (cGameObj *)cGameObj_childAt((cGameObj *)self, frame, 4);
                if (part != 0) {
                    float m[16] __attribute__((aligned(16)));
                    cVec v;

                    VU0_SQC2_VF0_MEM(&v, 0);
                    MtxInitRotY(m, self->rot.y);
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 0.2f;
                    cVec_applyMatrix(&v, m);
                    VU0_VADD_XYZ_IP(&v, 0, part->pos);
                    SetEffectPos(0, 0x4C, 0, &v, 1.0f, -1);
                }
                cCoreSave_addGameLevelPoint(&D_00569B70, 100);
                cEm00_setState(self, 1, 0x12, 0);
                return 1;
            }
            switch (self->take->kind) {
            default:
                if (attacker != 0) {
                    float d = Turn_dest(&self->pos->x, self->rot.y, &attacker->pos->x, 3.1415927f);
                    float ad;

                    if (d < 0.0f)
                        ad = -d;
                    else
                        ad = d;
                    if (1.5707964f < ad)
                        break;
                }
                if (self->unk760 < 1.5707964f) {
                    if (self->emFlags2 & 0x2000) {
                        Em_restoreCounterVital(self);
                        self->emFlags2 |= 0x4000;
                        return 1;
                    }
                    if (0.0f < self->unk173C) {
                        if (cCoreSave_getGameLevel(&D_00569B70) >= 3 && fRand0_1() <= 0.5f)
                            self->unk173C = 0.0f;
                        Em_restoreCounterVital(self);
                        func_00274238(self, 1);
                        self->hitSeSlot = -1;
                        self->hitSeKey = 0;
                        self->unk17BF = (unsigned int)irand() % 3;
                        return 0;
                    }
                    Em_restoreCounterVital(self);
                    cEm00_setState(self, 0, 0x6F, 0);
                    return 1;
                }
                break;
            case 9: case 0x1C: case 0x30: case 0x52:
                cEm00_setState(self, 1, 8, 2);
                return 1;
            case 0x55:
                cEm00_setState(self, 1, 3, 2);
                return 1;
            case 0x2D: case 0x32: case 0x34: {
                int frame[1];
                cGameObj *part;

                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 1, (cObj *)self, 0, 0, 0, 0);
                self->unk1740 = 60.0f;
                part = (cGameObj *)cGameObj_childAt((cGameObj *)self, frame, 4);
                if (part != 0) {
                    float m[16] __attribute__((aligned(16)));
                    cVec v;

                    VU0_SQC2_VF0_MEM(&v, 0);
                    MtxInitRotY(m, self->rot.y);
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = 0.2f;
                    cVec_applyMatrix(&v, m);
                    VU0_VADD_XYZ_IP(&v, 0, part->pos);
                    SetEffectPos(0, 0x4C, 0, &v, 1.0f, -1);
                }
                cCoreSave_addGameLevelPoint(&D_00569B70, 100);
                cEm00_setState(self, 1, 0x12, 0);
                return 1;
            }
            case 0x33: case 0x35:
                switch (self->emNo) {
                case 0x20F: case 0x210: case 0x211: case 0x226:
                case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                    cEm00_setState(self, 1, 4, 0);
                    return 1;
                default:
                    cEm00_setState(self, 1, 3, 0);
                    return 1;
                }
            }
        }
        if (ReturnZero_20D138(self))
            return 1;
        if (func_0020CAC8(self, 0))
            return 0;
        if (func_0020CD00(self))
            return 0;
        if (func_0020D140(self))
            return 0;
        if (func_0020D398(self))
            return 0;
        switch (self->take->kind) {
        default:
            if (D_005CB010 != 0 || func_0026F1D8(self) != 0 || (self->seqFlags & 0x100)) {
                self->step = 0;
                self->mode = 1;
                self->phase = 1;
                self->stepArg = 0;
                return 1;
            }
            self->stepArg = 0;
            self->mode = 1;
            self->phase = 0;
            self->step = 0;
            return 1;
        case 0x2C:
            self->hitPowerSum = 0;
            if (irand() & 1) {
                self->phase = 0;
                self->stepArg = 1;
                self->mode = 1;
            } else {
                cEm00_setState(self, 1, 1, 1);
                return 1;
            }
            self->step = 0;
            return 1;
        case 1: case 6: case 8: case 0xA: case 0xC: case 0xE: case 0xF: case 0x10: case 0x11:
        case 0x12: case 0x13: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A:
        case 0x1B:
            if (D_005CB010 != 0 || func_0026F1D8(self) != 0 || (self->seqFlags & 0x100)) {
                self->stepArg = 0;
                self->phase = 1;
                self->mode = 1;
            } else {
                self->stepArg = 0;
                self->phase = 1;
                self->mode = 1;
            }
            self->step = 0;
            return 1;
        case 0xD:
            cEm00_setState(self, 1, 4, 0);
            return 1;
        case 9: case 0xB: case 0x1C: case 0x30: case 0x52:
            self->mode = 1;
            self->stepArg = 2;
            self->phase = 8;
            self->hitPowerSum = 0;
            self->step = 0;
            return 1;
        case 0x14: case 0x53:
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        case 0x2A: case 0x2E: case 0x2F: case 0x31: case 0x32: case 0x34: case 0x36:
            self->stepArg = 0;
            self->phase = 1;
            self->mode = 1;
            self->hitPowerSum = 0;
            self->step = 0;
            return 1;
        case 0x33: case 0x35:
            cEm00_setState(self, 1, 3, 0);
            return 1;
        case 0x54:
            self->scale.y = 0.3f;
            self->hp = 0;
            cEm00_setState(self, 1, 0x13, 0);
            return 1;
        }
    }
    self->step = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatching", func_0020E480);
#endif

}
