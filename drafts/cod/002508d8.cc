/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING func_002508D8, an enemy's
 * knock-back hit reaction. C++ so that step 0's hit vector, step 1's child count (the dead
 * store of cGameObj_childAt) and the step frames share retail's slots at 0x0 and 0x10.
 * Still differs in step 0: retail loads the hit vector's z for capVu0Atan2 before its x. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern int cEm00_startHitUnitAim(cEm00 *self);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cOmWeapon_setFall(cOmWeapon *self);
extern void KillEffect(void *a0, int a1, int a2);
extern void func_002717D0(void *a0);
extern unsigned int func_00271EB0(cEm00 *self);
extern int func_002740D8(char *a0);
extern void func_00274FE8(void *a0);
extern void func_0027DB50(int a0, int a1);
extern int func_0026F1D8(void *a0);
extern int irand(void);

/* As in 00253de8.c, which owns Em_endFlinchDown. */
#define EMFLAG2_GET_UP          0x100000
#define EMFLAG1644_STAY_DOWN    0x800000

/* The frame: home * speedRate is built in tmp and returned in ret, as the
 * C++ operator* returns it, then assigned to nullSpeed (0025d0b8.c's form). */
typedef struct StepFrame {
    cVec ret;
    cVec tmp;
} StepFrame;

/* Ends the flinch of an enemy with no hit points left: get up (phase 2),
 * stay down (phase 3) or, when func_0025FE30 doesn't take over, fall (phase 1).
 * 00253de8.c's helper, copied until it moves to cEm00.h. */
static inline void Em_endFlinchDown(cEm00 *self)
{
    if (self->emFlags2 & EMFLAG2_GET_UP) {
        cEm00_setState(self, 2, 2, 0);
    } else if (self->flags1644 & EMFLAG1644_STAY_DOWN) {
        cEm00_setState(self, 2, 3, 0);
    } else if (func_0025FE30(self, 0x1000000, 0) != 0) {
        cEm00_setState(self, 2, 2, 0);
    } else {
        cEm00_setState(self, 2, 1, 0);
    }
}

/* Rooms 0x801 and 0x806, where some enemies use another second motion record. An inline
 * function returning the test makes cc1 build the flag and branch on it. */
#define EM_IN_ROOM_801_806 (GAMEWORK_AT(room) == 0x801 || GAMEWORK_AT(room) == 0x806)

/* Step 0 starts the hit: drop the held weapon one time in four (most
 * enemies), face the attack's push direction (stepArg 0; turned around when
 * it comes from behind, which sets stepArg 1), set the knock-back speed and
 * time, and start the motion for the enemy number and stepArg (stepArg 2
 * only turns and moves). It plays the hit sounds and effects. Step 1 runs the
 * knock-back (stepArg 2 turns toward the player and spins child part 0)
 * until it reaches home six times (step 2), the time runs out with emFlags
 * bit 0x4000000 set (step 6) or 90 frames pass (get up). Steps 2-3 play the
 * stop motion, dropping weapon36D at half hp now and then, and go on to
 * step 4 or get up after 60 frames. Steps 4-5 play the recovery motion and
 * then pick the next action by enemy number, or fall (no hp), or counter
 * attack from close by. Steps 6-7 play the slide-out motion and pick the next
 * action when it ends. */
__attribute__((section(".text.func_002508D8")))
void func_002508D8(cEm00 *self)
{
    unsigned short sel;
    unsigned int hit;
    int motA, motB;

    self->emFlags |= EMFLAG_ARMOR;
    switch (self->step) {
    case 0:
        if (self->unk6EC != 0) {
            switch (self->emNo) {
            default:
                if (!(irand() & 3))
                    ReleaseField6ECByTag564_26B1E8(self);
                break;
            case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x23A: case 0x24A: case 0x24B:
            case 0x25A:
                break;
            }
        }
        self->unk1710 = 0;
        if (self->take != 0 && self->stepArg != 1) {
            if (self->stepArg == 0) {
                StepFrame f;    /* the hit vector lands in the record's return slot at 0 */
                float ang;
                float turn;

                VU0_LQC2_SQC2_MEM(4, &f.ret, &self->take->hitVec);
                ang = capVu0Atan2(f.ret.x, f.ret.z);
                turn = Turn_dest_dir(self->rot.y, ang, 3.14159274f);
                turn = absf(turn);
                if (turn < 1.57079637f) {
                    self->stepArg = 1;
                    self->rot.y = ang;
                } else {
                    self->rot.y = ang + 3.14159274f;
                    self->rot.y = Adjust_theta(self->rot.y);
                }
            }
            self->timer2 = 30.0f;
            self->home.z = 1.5f;
            self->home.w = 1.0f;
            self->home.x = 0.0f;    /* in both arms: retail shares them as the arms' common tail */
            self->home.y = 0.0f;
        } else {
            self->timer2 = 5.0f;
            self->home.z = 0.3f;
            self->stepArg = 1;
            self->home.x = 0.0f;
            self->home.y = 0.0f;
        }
        if (func_002740D8((char *)self) != 0) { /* (char *): its definition takes a byte pointer */
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->stepArg) {
        default:
        case 0:
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE6C);
                motB = EM_RES_REC(EM_RES(self), 0xE70);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA28);
                motB = EM_RES_REC(EM_RES(self), 0xA2C);
                break;
            case 0x250: case 0x251:
                motA = EM_RES_REC(EM_RES(self), 0xA28);
                motB = EM_RES_REC(EM_RES(self), 0xA2C);
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, (short)(GetSeqSEBase(self) + 0x23), (cObj *)self,
                                   0, 0, 0, 0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x3164);
                motB = EM_RES_REC(EM_RES(self), 0x3168);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3338);
                motB = EM_RES_REC(EM_RES(self), 0x333C);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 0);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3850);
                motB = EM_RES_REC(EM_RES(self), 0x3854);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2A);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16D0);
                motB = EM_RES_REC(EM_RES(self), 0x16D4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16D0);
                motB = EM_RES_REC(EM_RES(self), 0x16D4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x570);
                motB = EM_RES_REC(EM_RES(self), 0x574);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E84);
                motB = EM_RES_REC(EM_RES(self), 0x2E88);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x1298);
                motB = EM_RES_REC(EM_RES(self), 0x129C);
                break;
            }
            func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
            self->home.z = -self->home.z;
            break;
        case 1:
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE8C);
                motB = EM_RES_REC(EM_RES(self), 0xE90);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA48);
                motB = EM_RES_REC(EM_RES(self), 0xA4C);
                break;
            case 0x250: case 0x251:
                motA = EM_RES_REC(EM_RES(self), 0xA48);
                motB = EM_RES_REC(EM_RES(self), 0xA4C);
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, (short)(GetSeqSEBase(self) + 0x23), (cObj *)self,
                                   0, 0, 0, 0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x3164);
                motB = EM_RES_REC(EM_RES(self), 0x3168);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3350);
                motB = EM_RES_REC(EM_RES(self), 0x3354);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 3);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3868);
                motB = EM_RES_REC(EM_RES(self), 0x386C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2D);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16F0);
                motB = EM_RES_REC(EM_RES(self), 0x16F4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16F0);
                motB = EM_RES_REC(EM_RES(self), 0x16F4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x594);
                motB = EM_RES_REC(EM_RES(self), 0x598);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E84);
                motB = EM_RES_REC(EM_RES(self), 0x2E88);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12B8);
                motB = EM_RES_REC(EM_RES(self), 0x12BC);
                break;
            }
            func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
            break;
        case 2:
            self->home.z = -self->home.z;
            moveMotion(self);
            break;
        }
        self->timer = 0.0f;
        self->timerB = 0;
        /* (cObj *): the enemy is the sound's object; it starts with cObj. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xC, (cObj *)self, 0, 0, 0, 0);
        cEmManage_setBigHitEff(&D_005864F0);
        func_002717D0(self);
        switch (self->emNo) {
        default:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2B, (cObj *)self, 0, 0, 0, 0);
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2E, (cObj *)self, 0, 0, 0, 0);
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226:
        case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, 0, 0, 0, 0);
            break;
        }
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 4, 0, 2, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 8, 0, 2, 0);
        self->step++;
        /* fall through */
    case 1:
        if (self->stepArg == 2) /* (cGameObj *): the enemy starts with cGameObj's fields. */
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, 0.39269909f);
        if (self->stepArg == 2) {
            int frame[3];
            /* (cGameObj *): the enemy starts with cGameObj's fields. */
            struct cOmBase *part = cGameObj_childAt((cGameObj *)self, frame, 0);

            part->rot.z += self->speedRate * 0.52359879f;
            part->rot.z = Adjust_theta(part->rot.z);
        } else {
            moveMotion(self);
        }
        {
            StepFrame f;
            float s = self->speedRate;
            cVec *t = &f.tmp;   /* reloaded through t, as in 0025d0b8.c */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->hitFlash < 3.0f)
            self->hitFlash = 3.0f;
        cEm00_armAttackGive(self, 1);
        hit = func_00271EB0(self);
        if (hit != 0) {
            if (hit < 3)
                break;
        }
        if (capVu0MagnitudeSqXZ(&self->posA.x, &self->pos->x) < self->speedRate * self->speedRate
            && ++self->timerB >= 6) {
            self->step = 2;
            break;
        }
        self->timer += self->speedRate;
        if (self->timer2 <= self->timer && (self->emFlags & 0x4000000)) {
            self->step = 6;
            break;
        }
        if (self->timer > 90.0f) {
            cEm00_setState(self, 2, 2, 1);
        }
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x580);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x57C);
                }
                break;
            case 0x256: case 0x27E:
                if (self->hp <= 0) {
                    if (EM_IN_ROOM_801_806) {
                        motA = EM_RES_REC(EM_RES(self), 0x578);
                        motB = EM_RES_REC(EM_RES(self), 0x580);
                    } else {
                        motA = EM_RES_REC(EM_RES(self), 0x578);
                        motB = EM_RES_REC(EM_RES(self), 0x57C);
                    }
                } else if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x2C1C);
                    motB = EM_RES_REC(EM_RES(self), 0x2C24);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x2C1C);
                    motB = EM_RES_REC(EM_RES(self), 0x2C20);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x578);
                motB = EM_RES_REC(EM_RES(self), 0x57C);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE74);
                motB = EM_RES_REC(EM_RES(self), 0xE78);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278:
                motA = EM_RES_REC(EM_RES(self), 0xA30);
                motB = EM_RES_REC(EM_RES(self), 0xA34);
                break;
            case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0x20AC);
                motB = EM_RES_REC(EM_RES(self), 0x20B0);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x316C);
                motB = EM_RES_REC(EM_RES(self), 0x3170);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3340);
                motB = EM_RES_REC(EM_RES(self), 0x3344);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 1);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3858);
                motB = EM_RES_REC(EM_RES(self), 0x385C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2B);
                KillEffect(self, 1, 2);
                self->emFlags2 &= ~0x20000000;
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16D8);
                motB = EM_RES_REC(EM_RES(self), 0x16DC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16D8);
                motB = EM_RES_REC(EM_RES(self), 0x16DC);
                break;
            case 0x220: case 0x221: case 0x222:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x580);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x578);
                    motB = EM_RES_REC(EM_RES(self), 0x57C);
                }
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E8C);
                motB = EM_RES_REC(EM_RES(self), 0x2E90);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12A0);
                motB = EM_RES_REC(EM_RES(self), 0x12A4);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
            case 0x27E:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A4);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A0);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x59C);
                motB = EM_RES_REC(EM_RES(self), 0x5A0);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE94);
                motB = EM_RES_REC(EM_RES(self), 0xE98);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA50);
                motB = EM_RES_REC(EM_RES(self), 0xA54);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0x316C);
                motB = EM_RES_REC(EM_RES(self), 0x3170);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3358);
                motB = EM_RES_REC(EM_RES(self), 0x335C);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 4);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3870);
                motB = EM_RES_REC(EM_RES(self), 0x3874);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2E);
                KillEffect(self, 1, 2);
                self->emFlags2 &= ~0x20000000;
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16F8);
                motB = EM_RES_REC(EM_RES(self), 0x16FC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16F8);
                motB = EM_RES_REC(EM_RES(self), 0x16FC);
                break;
            case 0x220: case 0x221: case 0x222:
                if (EM_IN_ROOM_801_806) {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A4);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x59C);
                    motB = EM_RES_REC(EM_RES(self), 0x5A0);
                }
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E8C);
                motB = EM_RES_REC(EM_RES(self), 0x2E90);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12C0);
                motB = EM_RES_REC(EM_RES(self), 0x12C4);
                break;
            }
        }
        if (self->weapon36D != 0 && self->hpMax / 2 >= self->hp && (irand() & 1)) {
            cOmWeapon_setFall(self->weapon36D);
            self->weapon36D = 0;
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        if (self->hitFlash < 8.0f)
            self->hitFlash = 8.0f;
        self->timer = 0.0f;
        self->timerC = 0;
        self->step++;
        /* fall through */
    case 3:
        self->motionFlags |= 8;
        if (moveMotion(self) != 0)
            self->timerC = 1;
        if (self->seqFlags & 0x10)
            self->timerC = 1;
        if (self->timerC != 0 && (self->emFlags & 0x4000000))
            self->step = 4;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer += self->speedRate;
        if (self->timer > 60.0f) {
            cEm00_setState(self, 2, 2, 1);
        }
        cEm00_armAttackGive(self, 4);
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x256: case 0x27E:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x584);
                    motB = EM_RES_REC(EM_RES(self), 0x588);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x2C28);
                    motB = EM_RES_REC(EM_RES(self), 0x2C2C);
                }
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE7C);
                motB = EM_RES_REC(EM_RES(self), 0xE80);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278:
                motA = EM_RES_REC(EM_RES(self), 0xA38);
                motB = EM_RES_REC(EM_RES(self), 0xA3C);
                break;
            case 0x279:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x20BC);
                    motB = EM_RES_REC(EM_RES(self), 0x20C0);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x20B4);
                    motB = EM_RES_REC(EM_RES(self), 0x20B8);
                }
                break;
            case 0x260:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x317C);
                    motB = EM_RES_REC(EM_RES(self), 0x3180);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x3174);
                    motB = EM_RES_REC(EM_RES(self), 0x3178);
                }
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3348);
                motB = EM_RES_REC(EM_RES(self), 0x334C);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 2);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3860);
                motB = EM_RES_REC(EM_RES(self), 0x3864);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2C);
                KillEffect(self, 1, 2);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16E0);
                motB = EM_RES_REC(EM_RES(self), 0x16E4);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16E0);
                motB = EM_RES_REC(EM_RES(self), 0x16E4);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x584);
                motB = EM_RES_REC(EM_RES(self), 0x588);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E94);
                motB = EM_RES_REC(EM_RES(self), 0x2E98);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12A8);
                motB = EM_RES_REC(EM_RES(self), 0x12AC);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
            case 0x27E:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x202: case 0x203: case 0x216: case 0x229: case 0x22A: case 0x24B:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE9C);
                motB = EM_RES_REC(EM_RES(self), 0xEA0);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA58);
                motB = EM_RES_REC(EM_RES(self), 0xA5C);
                break;
            case 0x260:
                if (self->hp <= 0) {
                    motA = EM_RES_REC(EM_RES(self), 0x317C);
                    motB = EM_RES_REC(EM_RES(self), 0x3180);
                } else {
                    motA = EM_RES_REC(EM_RES(self), 0x3174);
                    motB = EM_RES_REC(EM_RES(self), 0x3178);
                }
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3360);
                motB = EM_RES_REC(EM_RES(self), 0x3364);
                if (self->subA != 0)
                    func_0027DB50(self->subA, 5);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3878);
                motB = EM_RES_REC(EM_RES(self), 0x387C);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x2F);
                KillEffect(self, 1, 2);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x1700);
                motB = EM_RES_REC(EM_RES(self), 0x1704);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x1700);
                motB = EM_RES_REC(EM_RES(self), 0x1704);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x5A8);
                motB = EM_RES_REC(EM_RES(self), 0x5AC);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E94);
                motB = EM_RES_REC(EM_RES(self), 0x2E98);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12C8);
                motB = EM_RES_REC(EM_RES(self), 0x12CC);
                break;
            }
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->unk56E = 1;
        self->step++;
        /* fall through */
    case 5:
        if (moveMotion(self) != 0) {
            switch (self->emNo) {
            case 0x264: case 0x265:
                if (self->hp <= 0) {
                    cEm00_setState(self, 2, 0, 0);
                } else {
                    func_002705D8(self);
                }
                break;
            default:
                if (self->hp <= 0) {
                    Em_endFlinchDown(self);
                    break;
                }
                switch (self->emNo) {
                default:
                    if (cEm00_startHitUnitAim(self) == 0)
                        func_00274FE8(self);
                    break;
                case 0x260:
                    func_002705D8(self);
                    break;
                case 0x256: case 0x279: case 0x27E:
                    if (self->stepArg == 0)
                        func_002705D8(self);
                    else
                        func_00274FE8(self);
                    break;
                }
                break;
            }
            break;
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (!(self->seqFlags & 0x10))
            break;
        if (self->hp <= 0) {
            Em_endFlinchDown(self);
            break;
        }
        switch (self->emNo) {
        default:
            if (self->slowFlinch != 0 && self->unk56E != 0 && func_0026F1D8(self) == 0) {
                self->unk56E = 0;
                if (self->playerDist < 4.0f
                    && ((irand() & 3) || cCoreSave_getGameLevel(&D_00569B70) >= 3)) {
                    self->mode = 1;
                    self->hitFlash = 5.0f;
                    self->phase = 0x14;
                    self->stepArg = 0;
                    self->step = 0;
                }
            }
            break;
        case 0x220: case 0x221: case 0x222: case 0x223: case 0x256: case 0x260:
        case 0x264: case 0x265: case 0x26A: case 0x279: case 0x27E:
            break;
        }
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (self->stepArg == 0) {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x58C);
                motB = EM_RES_REC(EM_RES(self), 0x590);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3348);
                motB = EM_RES_REC(EM_RES(self), 0x334C);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3860);
                motB = EM_RES_REC(EM_RES(self), 0x3864);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xE84);
                motB = EM_RES_REC(EM_RES(self), 0xE88);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x16E8);
                motB = EM_RES_REC(EM_RES(self), 0x16EC);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x16E8);
                motB = EM_RES_REC(EM_RES(self), 0x16EC);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x58C);
                motB = EM_RES_REC(EM_RES(self), 0x590);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E9C);
                motB = EM_RES_REC(EM_RES(self), 0x2EA0);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12B0);
                motB = EM_RES_REC(EM_RES(self), 0x12B4);
                break;
            }
        } else {
            switch (self->emNo) {
            default:
                motA = EM_RES_REC(EM_RES(self), 0x5B0);
                motB = EM_RES_REC(EM_RES(self), 0x5B4);
                break;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
            case 0x245: case 0x246: case 0x247: case 0x24F: case 0x250: case 0x251:
            case 0x278: case 0x279:
                motA = EM_RES_REC(EM_RES(self), 0xA60);
                motB = EM_RES_REC(EM_RES(self), 0xA64);
                break;
            case 0x260:
                motA = EM_RES_REC(EM_RES(self), 0xA40);
                motB = EM_RES_REC(EM_RES(self), 0xA44);
                break;
            case 0x264:
                motA = EM_RES_REC(EM_RES(self), 0x3360);
                motB = EM_RES_REC(EM_RES(self), 0x3364);
                break;
            case 0x265:
                motA = EM_RES_REC(EM_RES(self), 0x3878);
                motB = EM_RES_REC(EM_RES(self), 0x387C);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = EM_RES_REC(EM_RES(self), 0xEA4);
                motB = EM_RES_REC(EM_RES(self), 0xEA8);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
                motA = EM_RES_REC(EM_RES(self), 0x1708);
                motB = EM_RES_REC(EM_RES(self), 0x170C);
                break;
            case 0x209: case 0x21F:
                motA = EM_RES_REC(EM_RES(self), 0x1708);
                motB = EM_RES_REC(EM_RES(self), 0x170C);
                break;
            case 0x220: case 0x221: case 0x222:
                motA = EM_RES_REC(EM_RES(self), 0x5B0);
                motB = EM_RES_REC(EM_RES(self), 0x5B4);
                break;
            case 0x223:
                motA = EM_RES_REC(EM_RES(self), 0x2E9C);
                motB = EM_RES_REC(EM_RES(self), 0x2EA0);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
            case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
            case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
                motA = EM_RES_REC(EM_RES(self), 0x12D0);
                motB = EM_RES_REC(EM_RES(self), 0x12D4);
                break;
            }
        }
        func_002A8578(self, motA, motB, 5, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 7:
        if (moveMotion(self) != 0) {
            if (self->hp <= 0)
                Em_endFlinchDown(self);
            else if (cEm00_startHitUnitAim(self) == 0)
                func_00274FE8(self);
            break;
        }
        self->home.z *= 0.95f;
        {
            StepFrame f;
            float s = self->speedRate;
            cVec *t = &f.tmp;   /* reloaded through t, as in 0025d0b8.c */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if ((self->seqFlags & 0x10) && self->hp <= 0)
            Em_endFlinchDown(self);
        break;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_002508D8);
#endif

}
