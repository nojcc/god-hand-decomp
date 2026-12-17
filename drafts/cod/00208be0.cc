/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING func_00208BE0, an enemy's
 * per-frame update. C++ so that the final block's vectors reuse the slots of the
 * player-distance block's (retail's 0x0 and 0x10); as plain C they get new slots.
 * Still differs: g++ keeps the cVtEnt8 entry of the mode's update method on the stack
 * (retail holds it in $s5 and saves one register more); the first argument of the
 * Turn_dest calls is loaded after Getplayer (retail loads it before); the two != -1
 * tests of the hit sound are addiu/bne (retail nor/beqz); and some delay slots and
 * scheduling around the player-distance switch and the wall test. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

struct ChargeObj;
struct DamageFiveObj;
struct TexObj;
struct SplashObj;

extern void ChargeObj_updateAuraEffect(struct ChargeObj *self);
extern void DamageFiveObj_clearHits(struct DamageFiveObj *self);
extern void TexObj_updateTexExchange(struct TexObj *self);
extern void cActionButton_set(void *, int, int, int, void *, void *, int);
extern void cDamageUnit_SetDamageCollActive_1FD610(char *a0, int id, int on);
extern void cEm00_aimPartAtPlayer(cEm00 *self);
extern void cEm00_setMeshHookDisplay(cEm00 *self);
extern void cEm00_stepTextureHide(cEm00 *self);
extern void cEm00_turnHeadToPlayer(cEm00 *self);
extern void cGameObj_checkWaterSplash(struct SplashObj *self);
extern void cModel_ScrollTexture(cModel *self, float f);
extern void cObjBase_SetSeqEffect(cObjBase *self);
extern cVec *func_0012A578(cVec *out, pl00 *pl, float s);
extern int func_0020A178(cEm00 *self, int kind);
extern void func_002685D0(void *a0);
extern void func_00268788(cEm00 *self);
extern void func_00268DC8(cEm00 *self);
extern void func_00269B50(cEm00 *self);
extern void func_0026A200(char *p);
extern void func_0026A3D8(cEm00 *self);
extern void func_0026EB20(cEm00 *self);
extern int func_0026F1D8(void *a0);
extern void func_0026F478(cEm00 *self);
extern void func_00270338(cEm00 *self);
extern void func_002714E8(char *self);
extern void func_00271810(cEm00 *self);
extern void func_00272DD8(cEm00 *self);
extern void func_00273748(char *s0);
extern void func_00275668(cEm00 *self);
extern void func_0028ED28(void *a0, int d);
extern void func_002DC740(void *arg);
extern void func_002DCD50(void *a0);
extern int irand(void);

extern cPmf D_003BF1A0[];               /* the per-mode update methods */
extern float D_003BF8A8;                /* enemy 0x26A's texture-scroll wobble phase */
extern signed char D_00586A30;
extern int D_00568288;                  /* the action-button list (cActionButton) */

typedef void (*Pfn)(void *self);
typedef cVec *(*VecFn)(void *self);

/* An object's lock-on point and its rotation (vtable entries 16 and 17), as
 * 002c45a8.c's objPos/objRot. Helpers, not a named player local: the local costs a
 * register copy before each call. */
static __inline__ cVec *objLockPos(cGameObj *o)
{
    return CVCALL_FN(o, 16, VecFn)(CVCALL_THIS(o, 16));
}

static __inline__ cVec *objRot(cGameObj *o)
{
    return CVCALL_FN(o, 17, VecFn)(CVCALL_THIS(o, 17));
}

/* cEm00 0x1710 is the fall speed, a float; cEm00.h types it int (decisions_needed.md). */
#define EM_FALL_SPEED(self) (*(float *)&(self)->unk1710)

/* Whether the hit that landed scores level points: kind 0x2C doesn't. */
static __inline__ int Em_hitScores(cEm00 *self)
{
    int scores = 1;

    if (self->take != 0 && self->take->kind == 0x2C)
        scores = 0;
    return scores;
}

/* The landed hit's attack kind, as int. A helper, not the field in the switch: a
 * switch on the short field narrows the index (lhu, sll, sra); retail switches with
 * lh and int arithmetic. */
static __inline__ int Em_takeKind(cEm00 *self)
{
    return self->take->kind;
}

/* Fade the enemy back in by 0.1 a frame; it's drawn see-through until fully in. */
static __inline__ void Em_fadeIn(cEm00 *self)
{
    self->tint.w += 0.1f;
    if (self->tint.w >= 1.0f) {
        self->tint.w = 1.0f;
        self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    } else {
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
    }
}

/* The per-frame update of an enemy, unless the game is frozen or in hit-stop:
 * the turns between it and the player; a landed hit's level points, combo score and
 * sound (func_0020A178 reports the hit); the frame flags and the countdowns; the
 * texture scroll; the player distance (enemy 0x264 from child 3, enemy 0x26A from a
 * point 14 ahead of it); the mode's update method; the fade with distance; the parts,
 * the walls and the floor; the velocity; the fall below the player into mode 2; the
 * per-enemy hit update; and the action button (cActionButton_set 3, 0x1B, 0x12) when
 * emFlags bit 0x01000000 is set, the player is within 8 and faces it within 75 degrees. */
__attribute__((section(".text.func_00208BE0")))
void func_00208BE0(cEm00 *self)
{
    if (D_00747A78 & GAMEFLAG_FREEZE)
        return;
    if (cDamageManage_CkHitStop(&D_00574380) != 0)
        return;

    if (self->emNo == 0x23B)
        self->hp = self->hpMax;
    {
        float d;

        self->unk75C = Turn_dest(&self->pos->x, self->rot.y, &Getplayer()->pos->x, 3.14159274f);
        d = self->unk75C;
        if (d < 0.0f)
            d = -d;
        self->unk760 = d;
        self->unk764 = Turn_dest(&Getplayer()->pos->x, Getplayer()->rot.y, &self->pos->x,
                                 3.14159274f);
        d = self->unk764;
        if (d < 0.0f)
            d = -d;
        self->hitSeKey = 0;
        self->unk768 = d;
    }
    self->hitSeSlot = -1;
    self->emFlags2 &= ~0x4000u;
    if (func_0020A178(self, -1) != 0) {
        self->unk17B0 = 15;
        if (self->hitKind == 6)
            self->slideTime = 0.0f;
        if (Em_hitScores(self)) {
            if (self->seqFlags & 0x100)
                cCoreSave_addGameLevelPoint(&D_00569B70, 15);
            switch (Em_takeKind(self)) {
            case 7: case 14: case 43:
                cCoreSave_addGameLevelPoint(&D_00569B70, 4);
                break;
            case 2: case 5:
                cCoreSave_addGameLevelPoint(&D_00569B70, 12);
                break;
            default:
            case 3: case 4: case 6: case 8: case 9: case 10: case 11: case 17: case 18:
            case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 27: case 28:
            case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37:
            case 38: case 39: case 40: case 41: case 42:
                cCoreSave_addGameLevelPoint(&D_00569B70, 16);
                break;
            case 1: case 12: case 13: case 15: case 16: case 26:
                cCoreSave_addGameLevelPoint(&D_00569B70, 24);
                break;
            }
        }
        if (self->take != 0) {
            int score = 0;

            switch (Em_takeKind(self)) {
            case 2: case 5: case 7: case 0x2B:
                score = 10;
                switch (self->emNo) {
                default:
                    break;
                case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C:
                case 0x22D: case 0x22E: case 0x22F: case 0x23A: case 0x241: case 0x24A:
                case 0x24B: case 0x25A:
                    score = 8;
                    break;
                case 0x204: case 0x209: case 0x21F: case 0x220: case 0x221: case 0x222:
                case 0x223: case 0x244: case 0x24F: case 0x250: case 0x251: case 0x252:
                case 0x256: case 0x25B: case 0x260: case 0x264: case 0x265: case 0x26A:
                case 0x275: case 0x276: case 0x278: case 0x279: case 0x27E:
                    score = 5;
                    break;
                }
                break;
            default:
                score = 15;
                switch (self->emNo) {
                default:
                    break;
                case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C:
                case 0x22D: case 0x22E: case 0x22F: case 0x23A: case 0x241: case 0x24A:
                case 0x24B: case 0x25A:
                    score = 12;
                    break;
                case 0x204: case 0x209: case 0x21F: case 0x220: case 0x221: case 0x222:
                case 0x223: case 0x244: case 0x24F: case 0x250: case 0x251: case 0x252:
                case 0x256: case 0x25B: case 0x260: case 0x264: case 0x265: case 0x26A:
                case 0x275: case 0x276: case 0x278: case 0x279: case 0x27E:
                    score = 8;
                    break;
                }
                score <<= irand() & 1;
                break;
            case 3:
                switch (self->emNo) {
                default:
                    score = 30;
                    if (self->slowFlinch != 0) {
                        if (fRand0_1() < 0.25f)
                            score = 999;
                    } else {
                        if (fRand0_1() < 0.5f)
                            score = 999;
                    }
                    break;
                case 0x204: case 0x208: case 0x20B: case 0x20E: case 0x213: case 0x214:
                case 0x215: case 0x217: case 0x21C: case 0x21F: case 0x220: case 0x221:
                case 0x222: case 0x223: case 0x244: case 0x24F: case 0x25B: case 0x270:
                case 0x271: case 0x272: case 0x273: case 0x274: case 0x275: case 0x276:
                case 0x278: case 0x279:
                    score = 30;
                    if (fRand0_1() < 0.25f)
                        score = 999;
                    break;
                case 0x250: case 0x251: case 0x252: case 0x256: case 0x260: case 0x264:
                case 0x265: case 0x26A: case 0x27E:
                    score = 35;
                    break;
                }
                break;
            case 0x2C: case 0x2D:
                break;
            case 0x34: case 0x35:
                score = 50;
                break;
            }
            if (self->unk17CC <= 0.0f && score > 0) {
                if (self->seqFlags & 0x100)
                    score *= 3;
                func_0028ED28(self, score);
            }
        }
        func_00271810(self);
        if (self->take != 0) {
            int slot = self->take->unk40;
            short key = self->take->unk44;
            int play = 1;

            if (slot == 0 && self->hitSeSlot != -1) {
                cSnd_SeCall_2CBA48(sndSys(), self->hitSeSlot, self->hitSeKey, (struct cObj *)self,
                                   0, 0, 0, 0);
                if (key == 10 || key == 100)
                    play = 0;
            }
            if (play) {
                if (slot != -1)
                    cSnd_SeCall_2CBA48(sndSys(), slot, key, (struct cObj *)self, 0, 0, 0, 0);
                else
                    cSnd_SeCall_2CBA48(sndSys(), 0, 10, (struct cObj *)self, 0, 0, 0, 0);
            }
        }
    }
    self->emFlags2 &= 0xFFB1DBBBu;
    self->emFlags &= 0x77288B82;
    self->unk617 = 0;
    if (self->emFlags2 & 0x200000)
        self->unk617 = 1;
    switch (self->emNo) {
    default:
        break;
    case 0x260: case 0x264: case 0x265: case 0x26A:
        self->emFlags |= 0x200000;
        break;
    }
    if (self->unk16DC != 0)
        self->unk16DC--;
    if (self->unk16E0 != 0)
        self->unk16E0--;
    if (self->unk16EC != 0)
        self->unk16EC--;
    if (self->hp <= 0)
        self->unk16EC = 0;
    if ((short)self->unk17CA != 0)  /* (short): retail tests it signed, lh */
        self->unk17CA--;
    if (self->unk17CC > 0.0f) {
        self->unk17CC -= self->speedRate;
        if (self->unk17CC <= 0.0f) {
            self->unk5B4 = 0;
            self->emFlags2 &= ~0x10000000u;
        }
    }
    if (self->unk1714 > 0.0f)
        self->unk1714 -= self->speedRate;
    if (self->idleTimer > 0.0f)
        self->idleTimer -= self->speedRate;
    if (self->unk1720 > 0.0f)
        self->unk1720 -= self->speedRate;
    if (self->unk1724 > 0.0f)
        self->unk1724 -= self->speedRate;
    if (self->unk1728 > 0.0f)
        self->unk1728 -= self->speedRate;
    if (self->unk17B0 != 0)
        self->unk17B0--;
    if (self->unk172C > 0.0f)
        self->unk172C -= self->speedRate;
    if (self->unk1730 > 0.0f)
        self->unk1730 -= self->speedRate;
    if (self->unk173C > 0.0f)
        self->unk173C -= self->speedRate;
    if (self->unk1740 > 0.0f)
        self->unk1740 -= self->speedRate;
    if (self->unk1744 > 0.0f)
        self->unk1744 -= self->speedRate;
    if (self->unk1734 > 0.0f)
        self->unk1734 -= self->speedRate;
    if (self->unk1748 > 0.0f)
        self->unk1748 -= self->speedRate;
    if (self->unk174C > 0.0f)
        self->unk174C -= self->speedRate;
    if (self->unk1750 > 0.0f)
        self->unk1750 -= self->speedRate;
    if (self->unk1760 > 0.0f)
        self->unk1760 -= self->speedRate;
    if (self->unk1764 > 0.0f)
        self->unk1764 -= self->speedRate;
    if (self->unk1768 > 0.0f)
        self->unk1768 -= self->speedRate;
    if (self->unk176C > 0.0f)
        self->unk176C -= self->speedRate;
    if (self->unk1770 > 0.0f)
        self->unk1770 -= self->speedRate;
    if (self->seqFlags & 8)
        self->unk1754 = 10.0f;
    else if (self->unk1754 > 0.0f)
        self->unk1754 -= self->speedRate;
    if (self->emNo == 0x224 && self->weapon375 != 0)
        SetOrientByType_26AF20(self, (int)self->weapon375, 8);  /* (int): declared int there */
    if (self->slideTime > 0.0f && self->slideTime != 999999.9f)
        self->slideTime -= self->speedRate;
    if (self->hp > 0) {
        if (self->emNo == 0x26A) {
            float rate = (capVu0Sin(D_003BF8A8) * 0.5f + 1.0f) * 2.0f * self->speedRate;

            D_003BF8A8 = D_003BF8A8 + self->speedRate * 10.0f * 0.0174532924f;
            D_003BF8A8 = Adjust_theta(D_003BF8A8);
            cModel_ScrollTexture((cModel *)self, rate);
        } else {
            cModel_ScrollTexture((cModel *)self, self->speedRate);
        }
    } else {
        cModel_ScrollTexture((cModel *)self, 0.0f);
    }
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 1);
    self->objFlags &= ~0x10000;
    if (self->emNo == 0x26A) {
        self->life = 6000;
        self->objFlags |= 0x10000;
    }
    {
        cVec v;
        float m[4][4];
        int frame[3];                   /* cGameObj_childAt's dead count store */
        cVec old;
        CVEC_TEMPS;
        struct AK_HIT_INFO *info;
        unsigned short *ground;
        cGameObj *pl;

        DamageFiveObj_clearHits((struct DamageFiveObj *)self);
        self->motionFlags &= ~8;
        pl = Getplayer();
        func_0012A578(&v, (pl00 *)pl, 3.0f);    /* (pl00 *): Getplayer() returns the base */
        cVec_copy3(&self->wallPoint, &v);
        VU0_SQC2_VF0_MEM(&v, 0);
        switch (self->emNo) {           /* default between the cases: retail's arm order */
        case 0x264: {
            struct cOmBase *part;

            self->playerDist = capVu0MagnitudeSqXZ(&self->wallPoint.x, &self->pos->x);
            part = cGameObj_childAt((cGameObj *)self, frame, 3);
            if (part != 0)
                self->playerDist = capVu0MagnitudeSqXZ(&self->wallPoint.x,
                                                       &((cGameObj *)part)->pos->x);
            break;
        }
        default:
            self->playerDist = capVu0MagnitudeSqXZ(&self->wallPoint.x, &self->pos->x);
            break;
        case 0x26A: {
            float d;

            MtxInitRotY(&m[0][0], self->rot.y);
            CopyVec3ToField30_147C40(&m[0][0], &self->pos->x);
            v.x = 0.0f;
            v.z = 14.0f;
            v.y = 0.0f;
            sceVu0ApplyMatrix(&v, m, &v);
            v.y = pl->pos->y;
            self->playerDist = capVu0MagnitudeSqXZ(&self->wallPoint.x, &v.x);
            self->unk75C = Turn_dest(&v.x, self->rot.y, &Getplayer()->pos->x, 3.14159274f);
            d = self->unk75C;
            if (d < 0.0f)
                d = -d;
            self->unk760 = d;
            self->unk764 = Turn_dest(&Getplayer()->pos->x, Getplayer()->rot.y, &v.x, 3.14159274f);
            d = self->unk764;
            if (d < 0.0f)
                d = -d;
            self->unk768 = d;
            break;
        }
        }
    self->unk258 &= 0x7FFFFFFF;
    if (self->seqFlags & 0x424)
        self->unk258 |= 0x80000000;
    self->objFlags &= ~0x40000;
    if (self->emNo == 0x264)
        self->objFlags |= 0x40000;
    {
        short idx;
        Pfn fn;
        cVtEnt8 e;

        idx = D_003BF1A0[self->mode].index;
        if (idx >= 0) {
            e = (*(cVtEnt8 **)((char *)self + D_003BF1A0[self->mode].u.delta2))[idx - 1];
            fn = e.pfn;
        } else {
            fn = D_003BF1A0[self->mode].u.pfn;
        }
        {
            short d = D_003BF1A0[self->mode].delta;
            int off = idx >= 0 ? e.delta + d : d;

            fn((char *)self + off);
        }
    }
    if (self->take != 0) {
        if (self->unk1770 != 0.0f) {
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->take, self->sphereId[0], 0);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->take, self->sphereId[1], 0);
        } else {
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->take, self->sphereId[0], 1);
            cDamageUnit_SetDamageCollActive_1FD610((char *)self->take, self->sphereId[1], 1);
        }
    }
    if (self->unk16F8 != 0) {
        self->unk16F8--;
        self->emFlags |= 0x1000;
    }
    if ((self->seqFlags & 4) || (self->emFlags & 0x20) || cEm00_ckInView((cGameObj *)self) == 0
        || (self->emFlags & 0x8000) || (self->emFlags & 0x30000))
        self->unk258 |= 0x80000000;
    if (!(self->mode == 2 && self->phase == 2))
        cObjBase_SetSeqEffect((cObjBase *)self);
    self->objFlags &= ~2u;              /* unsigned: retail builds the mask with lui/ori */
    if (!(self->mode == 2 && self->phase == 2) && !(self->emFlags & 0x08000000)) {
        if (self->unk1868 != 0) {
            if ((self->emFlags & 0x8000) && self->playerDist > 900.0f) {
                if (self->tint.w > 1.0f)
                    self->tint.w = 1.0f;
                self->tint.w -= 0.1f;
                self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
                if (self->tint.w <= 0.15f) {
                    self->tint.w = 0.0f;
                    self->objFlags |= 2;
                    self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
                }
            } else {
                Em_fadeIn(self);
            }
        } else {
            Em_fadeIn(self);
        }
    }
    if (self->unk623 != 0)
        self->objFlags |= 2;
    if ((self->emFlags & 0x8000) && self->unk1868 != 0) {
        if (cEm00_ckInView((cGameObj *)self) != 0 && self->tint.w > 0.0f) {
            func_00275668(self);
            cModel_calcParts((cModel *)self);
            IK_InverseKinematics(self->ik, self);
            cModel_calcWorldParts((cModel *)self);
            func_002714E8((char *)self);
        }
        ChargeObj_updateAuraEffect((struct ChargeObj *)self);
        func_002685D0(self);
        func_00268DC8(self);
        cEm00_setMeshHookDisplay(self);
        func_00269B50(self);
        cEm00_turnHeadToPlayer(self);
        cEm00_aimPartAtPlayer(self);
    } else {
        func_0026A3D8(self);
        TexObj_updateTexExchange((struct TexObj *)self);
        cEm00_stepTextureHide(self);
        func_0026EB20(self);
        func_00275668(self);
        if (cEm00_ckInView((cGameObj *)self) != 0 || self->unk1868 == 0) {
            cModel_calcParts((cModel *)self);
            IK_InverseKinematics(self->ik, self);
            cModel_calcWorldParts((cModel *)self);
            func_002714E8((char *)self);
        }
        ChargeObj_updateAuraEffect((struct ChargeObj *)self);
        func_002685D0(self);
        func_00268788(self);
        func_00268DC8(self);
        cEm00_setMeshHookDisplay(self);
        func_00269B50(self);
        cEm00_turnHeadToPlayer(self);
        func_0026A200((char *)self);
        func_00272DD8(self);
        func_0026F478(self);
        func_00270338(self);
        cEm00_aimPartAtPlayer(self);
    }
    func_00273748((char *)self);
    {
        CVEC_ZERO(old);
        cVec_copy3(&old, self->pos);
        self->groundKind = 0;
        self->unk480.x = 0.0f;
        self->unk480.z = 0.0f;
        self->unk480.y = 1.0f;
        cCollisionSolidManage_ChkHit(&D_00462FC0, (cGameObj *)self);
        if (self->emNo != 0x26A) {
            if (!(self->emFlags & 0x20000)) {
                CVEC_ZERO(ret_);
                if (ChkCollScrWall((cGameObj *)self, self->unk16CC, &ret_,
                                   (self->seqFlags & 4) ? 0x124 : 0, &info, 0, 0) != 0) {
                    self->pos->x = ret_.x;
                    self->pos->z = ret_.z;
                }
            }
            if (!(self->emFlags & 0x10000)) {
                float floor;

                CVEC_ZERO(ret_);
                /* the floor normal; ground gets the hit record, read for its first halfword
                 * (AK_HIT_INFO has no layout yet) */
                if (func_001329C0((cGameObj *)self, &ret_, &self->unk480,
                                  (struct AK_HIT_INFO **)&ground, 10.0f)
                    != 0) {
                    floor = ret_.y;
                    self->groundKind = *ground;
                } else {
                    floor = self->pos->y - 10.0f;
                    self->unk480.y = 1.0f;
                    self->unk480.x = 0.0f;
                    self->unk480.z = 0.0f;
                }
                EM_FALL_SPEED(self) -= self->unk170C * self->speedRate;
                if (EM_FALL_SPEED(self) < -1.0f)
                    EM_FALL_SPEED(self) = -1.0f;
                self->emFlags &= ~0x04000000;
                self->pos->y += EM_FALL_SPEED(self) * self->speedRate;
                if (self->pos->y < floor) {
                    self->pos->y = floor;
                    self->unk1710 = 0;
                    self->emFlags |= 0x04000000;
                }
            }
        }
        CVEC_SUB(self->pos, &old);
        CVEC_FROM_RET(self->vel);
    }
    cGameObj_checkWaterSplash((struct SplashObj *)self);
    cVec_copy3(&self->posA, self->pos);
    if (self->mode != 2 && self->pos->y < Getplayer()->pos->y - 50.0f) {
        self->phase = 2;
        self->stepArg = 1;
        self->hp = 0;
        self->mode = 2;
        self->step = 0;
    }
    if (self->seqFlags & 0x800)
        func_00292F70(&D_005864F0, self->pos);
    if (self->emFlags & 2)
        Obj293_SetByte_53A_2(&D_005864F0);
    if ((func_0026F1D8(self) != 0 && self->hp > 0 && !(self->seqFlags & 0xC))
        || (self->emFlags & 0x40000)) {
        switch (self->emNo) {
        default:
            break;
        case 0x220: case 0x221: case 0x222:
            if (self->hp < 6)
                func_002DC740(self);
            else
                func_002DCD50(self);
            break;
        case 0x223: case 0x241: case 0x250: case 0x251: case 0x256: case 0x260: case 0x264:
        case 0x265: case 0x26A: case 0x275: case 0x276: case 0x278: case 0x279: case 0x27E:
            if (!(self->emFlags & 0x800000))
                func_002DCD50(self);
            break;
        case 0x200: case 0x201: case 0x202: case 0x203: case 0x204: case 0x205: case 0x206:
        case 0x207: case 0x208: case 0x209: case 0x20A: case 0x20B: case 0x20C: case 0x20D:
        case 0x20E: case 0x20F: case 0x210: case 0x211: case 0x213: case 0x214: case 0x215:
        case 0x216: case 0x217: case 0x218: case 0x21A: case 0x21B: case 0x21C: case 0x21D:
        case 0x21E: case 0x21F: case 0x224: case 0x225: case 0x226: case 0x227: case 0x228:
        case 0x229: case 0x22A: case 0x22B: case 0x22C: case 0x22D: case 0x22E: case 0x22F:
        case 0x23A: case 0x23B: case 0x240: case 0x242: case 0x243: case 0x244: case 0x245:
        case 0x246: case 0x247: case 0x248: case 0x249: case 0x24A: case 0x24B: case 0x24C:
        case 0x24D: case 0x24E: case 0x24F: case 0x252: case 0x25A: case 0x25B: case 0x270:
        case 0x271: case 0x272: case 0x273: case 0x274:
            func_002DCD50(self);
            break;
        }
    } else {
        self->unk620 = 0;
    }
    if (self->hitKind == 16 && self->slideTime > 0.0f)
        D_00586A30 = 10;
    if ((self->emFlags2 & 0x20000000) && self->hp > 0) {
        if (self->unk186C > 0) {
            self->unk186C--;
        } else if (irand() & 1) {
            cSnd_SeCall_2CBA48(sndSys(), 1, 0x1E, (struct cObj *)self, 0, 0, 0, 0);
            self->unk186C = 40;
        } else {
            cSnd_SeCall_2CBA48(sndSys(), 1, 0x1F, (struct cObj *)self, 0, 0, 0, 0);
            self->unk186C = 20;
        }
    }
    }
    if (self->emFlags & 0x01000000) {
        cVec d;
        cVec diff;
        cVec *lock = objLockPos(Getplayer());
        cVec *at = CVCALL_FN(self, 13, VecFn)(CVCALL_THIS(self, 13));

        VU0_ZERO_VSUB_XYZ_MEM(&diff, 0, lock, at);
        VU0_LQC2(4, &diff, 0);
        VU0_SQC2_MEM(4, &d, 0);
        if (capVu0LengthSq(&d) < 64.0f) {
            cVec *from;
            cVec *rot;

            from = objLockPos(Getplayer());
            rot = objRot(Getplayer());
            if (Dest_ck(&from->x, rot->y, &CVCALL_FN(self, 13, VecFn)(CVCALL_THIS(self, 13))->x,
                        1.30899692f) != 0)
                cActionButton_set(&D_00568288, 3, 0x1B, 0x12, 0, 0, 0);
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_00208BE0);
#endif

}
