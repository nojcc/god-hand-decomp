/* sn-2.95.3-136 */
/* func_0022E9E8: an enemy's leap with an optional partner (foe, 0x6B4), run on the step
 * byte (0x2F6) through table D_00438DE0 (0x22EA64). Retail lists it at 0x3BF3CC, after
 * cEm00_stepFollowTurnPhase38. The step argument (0x2F7) picks the variant; it counts as
 * a partner leap only while foe is set.
 * - Every frame: unk1724 = 300 (0x22EA20), emFlags2 bit 0x4, collision off (0x22EA34);
 *   with a step argument, unk617 = 1 and hitFlash = 2 (0x22EA50).
 * - Step 0 (0x22EA80) starts motion 0x215C, sets unk590 to 0.04 of the way to unk580 and
 *   drops the step argument with no foe (0x22EB24).
 * - Step 1 (0x22EB34): with seqFlags bit 0x4, turns toward unk580, moves by unk590 and
 *   sets timerA; otherwise turns toward the foe (partner leap, timerA set) or the player.
 *   Motion end goes on.
 * - Step 2 (0x22EC6C) starts the motion for the step argument (table D_00438E10), aims
 *   unk580 at the foe (or the own position) and scales unk590 by 1/11, 1/14, 1/17 or 1/19
 *   for arguments 1 to 4 (table D_00438E30).
 * - Step 3 (0x22EE38): with seqFlags bit 0x4, moves by unk590; on a partner leap with
 *   timerA set, takes the foe's yaw and closes a tenth of the ground distance each frame
 *   (0x22EF2C). Motion end stores the height above the foe in timer2 (0x22F034).
 * - Step 4 (0x22F044) starts motion 0x21EC with unk568 set, else 0x21CC; step 5 (0x22F0C4)
 *   rides the foe's position raised by timer2, turning toward the player while unk568.
 * - Step 6 (0x22F1AC) starts motion 0x21E4 or 0x21D4, timer = 180, timer3 = the yaw,
 *   unk590 = (0, 0, 0.15). Step 7 (0x22F22C): alone, turns timer3 toward the player past
 *   a distance of 16, plays sound 0x26 every 10 frames (0x22F310), moves by unk590 turned
 *   by timer3 and goes to step 8 when timer runs out; on a partner leap, rides as in step 5.
 * - Step 8 (0x22F4A0) starts motion 0x21DC, unk5B4 = 99999, calls func_0026F120; step 9
 *   (0x22F4EC) turns collision on and calls func_00270C78 at motion end.
 * - Without a step argument, motion end calls StoreMotionParamsBoth_2609A8 and
 *   func_00260B30 (0x22F560).
 * - On a partner leap from step 3 on, once the foe's mode is nonzero, or it is mode 0,
 *   phase 0x40 at step 8 or later (0x22F594..0x22F5C8), turns by +50, -50, +100 or -100
 *   degrees for arguments 1 to 4 (table D_00438E50) and goes to mode 1, phase 3, step
 *   argument 1 (0x22F660).
 * What differs from retail: the step 2 scale switch multiplies in each case, where retail
 * loads each scale and shares one multiply (0x22EDCC..0x22EE24); the unk590 copies load
 * all three floats before storing (0x22EAE4..0x22EAF8, 0x22ED8C..0x22EDA0); the motion
 * records in steps 2 and 6 load straight into a1 and a2 (0x22EC98..0x22ECE8,
 * 0x22F1B4..0x22F1E4); step 6's stores are ordered differently (0x22F21C..0x22F228); and
 * the foe test branches where retail uses two movz (0x22F594..0x22F5C8). */

#include "include_asm.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

#ifdef NON_MATCHING

/* Retail reads the foe's mode, phase, step and step argument as one ld (0x22F598), as
 * func_0022C3F8 does (src/cod/0022c3f8.c:79); cEmActor names none of them. */
#define EM_STATE(a) (*(long *)((char *)(a) + 0x2F0))

#define MOTION(a, b, mode) \
    { \
        int p = EM_RES(self); \
        func_002A8578(self, EM_RES_REC(p, a), EM_RES_REC(p, b), mode, 0.0f, 0, 0); \
    }

#define PARTNER (self->stepArg != 0 && foe != 0)

#define MOVE_BY_590() \
    { \
        CVEC_TEMPS; \
 \
        { \
            float k = self->speedRate; \
            cVec *tp = &tmp_; \
 \
            CVEC_COPY(tmp_, &self->unk590); \
            CVEC_MUL_SCALAR(tmp_, k); \
            CVEC_COPY(ret_, tp); \
        } \
        CVEC_ADD_TO(*self->pos, &ret_); \
    }

#define AIM_590_AT(tgt) \
    { \
        CVEC_TEMPS; \
 \
        CVEC_SUB(tgt, self->pos); \
        CVEC_ASSIGN_ARG(self->unk590, ret_); \
    }

#define RIDE_FOE() \
    { \
        if (self->unk568 != 0) \
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, \
                                self->speedRate * 0.19634955f); \
        { \
            cVec *dp = self->pos; \
 \
            CVEC_ASSIGN(*dp, foe->pos); \
        } \
        self->pos->y += self->timer2; \
    }

/* cEm00 starts with cGameObj's fields (cEm00.h:221), so self is passed as the cGameObj,
 * cObjBase or cObj these functions take. */
__attribute__((section(".text.func_0022E9E8")))
void func_0022E9E8(cEm00 *self)
{
    cEm00 *foe;

    self->unk1724 = 300.0f;
    foe = self->foe;
    self->emFlags2 |= 4;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    if (self->stepArg != 0) {
        self->unk617 = 1;
        self->hitFlash = 2.0f;
    }

    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        {
            int p = EM_RES(self);

            func_002A8578(self, EM_RES_REC(p, 0x215C), EM_RES_REC(p, 0x2160), 3, 1.0f, 0, 0);
        }
        AIM_590_AT(&self->unk580);
        CVEC_MUL_SCALAR(self->unk590, 0.04f);
        self->timerA = 0;
        if (foe == 0)
            self->stepArg = 0;
        self->step++;
    case 1:
        self->hitFlash = 2.0f;
        if (self->seqFlags & 4) {
            cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * 0.5235988f);
            MOVE_BY_590();
            self->timerA = 1;
        } else if (self->timerA != 0) {
            if (!PARTNER)
                cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                    self->speedRate * 0.5235988f);
            else
                cGameObj_SetTgtTurn((cGameObj *)self, foe->pos, self->speedRate * 0.5235988f);
        } else {
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.5235988f);
        }
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    case 2:
        {
            int p;
            int a;
            int b;

            switch (self->stepArg) {
            case 0:
            default:
                p = EM_RES(self);
                a = EM_RES_SLOT(p, 0x219C);
                b = EM_RES_SLOT(p, 0x21A0);
                break;
            case 1:
                p = EM_RES(self);
                a = EM_RES_SLOT(p, 0x21AC);
                b = EM_RES_SLOT(p, 0x21B0);
                break;
            case 2:
                p = EM_RES(self);
                a = EM_RES_SLOT(p, 0x21B4);
                b = EM_RES_SLOT(p, 0x21B8);
                break;
            case 3:
                p = EM_RES(self);
                a = EM_RES_SLOT(p, 0x21BC);
                b = EM_RES_SLOT(p, 0x21C0);
                break;
            case 4:
                p = EM_RES(self);
                a = EM_RES_SLOT(p, 0x21C4);
                b = EM_RES_SLOT(p, 0x21C8);
                break;
            }
            func_002A8578(self, a + p, b + p, 3, 0.0f, 0, 0);
        }
        {
            cVec *tgt = &self->unk580;

            CVEC_ASSIGN(*tgt, self->pos);
            if (PARTNER)
                CVEC_ASSIGN(*tgt, foe->pos);
            AIM_590_AT(tgt);
        }
        switch (self->stepArg) {
        case 0:
            break;
        case 1:
            CVEC_MUL_SCALAR(self->unk590, 0.09090909f);
            break;
        case 2:
            CVEC_MUL_SCALAR(self->unk590, 0.071428575f);
            break;
        case 3:
            CVEC_MUL_SCALAR(self->unk590, 0.05882353f);
            break;
        case 4:
            CVEC_MUL_SCALAR(self->unk590, 0.05263158f);
            break;
        }
        self->timerA = 0;
        self->step++;
    case 3:
        if (PARTNER)
            self->emFlags |= 0x10000;
        self->hitFlash = 2.0f;
        if (!PARTNER)
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.5235988f);
        if (self->seqFlags & 4) {
            MOVE_BY_590();
            self->timerA = 1;
        } else if (PARTNER) {
            if (self->timerA != 0) {
                cVec v;
                CVEC_TEMPS;

                self->rot.y += Turn_dest_dir(self->rot.y, foe->rot.y,
                                             self->speedRate * 0.5235988f);
                self->rot.y = Adjust_theta(self->rot.y);
                CVEC_ZERO(v);
                {
                    cVec *r_ = &ret_;

                    CVEC_SUB(foe->pos, self->pos);
                    if (&v != r_) {
                        v.x = ret_.x;
                        v.y = ret_.y;
                        v.z = ret_.z;
                    }
                }
                v.y = 0.0f;
                CVEC_MUL_SCALAR(v, self->speedRate * 0.1f);
                CVEC_ADD_TO(*self->pos, &v);
            } else {
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580,
                                    self->speedRate * 0.5235988f);
            }
        }
        if (moveMotion(self) != 0) {
            self->timer2 = 0.0f;
            if (PARTNER)
                self->timer2 = self->pos->y - foe->pos->y;
            self->step = 4;
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            int a;
            int b;

            if (self->unk568 != 0) {
                int p = EM_RES(self);

                a = EM_RES_REC(p, 0x21EC);
                b = EM_RES_REC(p, 0x21F0);
            } else {
                int p = EM_RES(self);

                b = EM_RES_REC(p, 0x21CC);
                a = b;
            }
            self->timer2 = 0.0f;
            if (PARTNER)
                self->timer2 = self->pos->y - foe->pos->y;
            func_002A8578(self, a, b, 3, 0.0f, 0, 0);
        }
        self->step++;
    case 5:
        if (PARTNER)
            self->emFlags |= 0x10000;
        if (moveMotion(self) != 0)
            self->step++;
        if (PARTNER)
            RIDE_FOE();
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    case 6:
        {
            int p = EM_RES(self);
            int a;
            int b;

            if (self->unk568 != 0) {
                a = EM_RES_SLOT(p, 0x21E4);
                b = EM_RES_SLOT(p, 0x21E8);
            } else {
                a = EM_RES_SLOT(p, 0x21D4);
                b = EM_RES_SLOT(p, 0x21D8);
            }
            func_002A8578(self, a + p, b + p, 3, 0.0f, 0, 0);
        }
        self->timer = 180.0f;
        self->timer3 = self->rot.y;
        self->unk590.z = 0.15f;
        self->unk60C = 0.0f;
        self->step++;
        self->unk590.x = 0.0f;
        self->unk590.y = 0.0f;
    case 7:
        if (PARTNER)
            self->emFlags |= 0x10000;
        if (!PARTNER) {
            if (self->playerDist > 16.0f) {
                float *from = &self->pos->x;

                self->timer3 += Turn_dest(from, self->timer3, &Getplayer()->pos->x,
                                          self->speedRate * 0.15707964f);
                self->timer3 = Adjust_theta(self->timer3);
            }
            self->unk60C -= self->speedRate;
            if (self->unk60C <= 0.0f) {
                self->unk60C = 10.0f;
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x26, (struct cObj *)self, 0, 0, 0, 0);
            }
        }
        if (PARTNER)
            RIDE_FOE();
        if (!PARTNER) {
            cVec v;
            CVEC_TEMPS;
            float m[4][4];

            CVEC_ZERO(v);
            MtxInitRotY(&m[0][0], self->timer3);
            {
                cVec *t_ = &tmp_;

                CVEC_COPY(tmp_, &self->unk590);
                sceVu0ApplyMatrix(&t_->x, &m[0][0], &t_->x);
                CVEC_COPY(ret_, t_);
            }
            CVEC_FROM_RET(v);
            CVEC_MUL_SCALAR(v, self->speedRate);
            CVEC_ADD_TO(*self->pos, &v);
        }
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (!PARTNER) {
            self->timer -= self->speedRate;
            if (self->timer <= 0.0f)
                self->step = 8;
        }
        break;
    case 8:
        MOTION(0x21DC, 0x21E0, 0);
        self->unk5B4 = 99999;
        func_0026F120(self);
        self->step++;
    case 9:
        cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 1);
        if (moveMotion(self) != 0)
            func_00270C78(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    }
    if (self->stepArg == 0 && (self->seqFlags & GAMEOBJ_MOTION_END)) {
        StoreMotionParamsBoth_2609A8(self, 0x50, 0x25, 0x3E, -1, 0);
        func_00260B30(self);
    }
    if (foe != 0 && self->step >= 3 && self->stepArg != 0) {
        int turn = 0;

        if (foe->mode != 0)
            turn = 1;
        if ((EM_STATE(foe) & 0xFFFF00000000L) == 0x400000000000L && foe->step >= 8)
            turn = 1;
        if (turn) {
            switch (self->stepArg) {
            case 0:
                break;
            case 1:
                self->rot.y += 0.87266463f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 2:
                self->rot.y += -0.87266463f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 3:
                self->rot.y += 1.7453293f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            case 4:
                self->rot.y += -1.7453293f;
                self->rot.y = Adjust_theta(self->rot.y);
                break;
            }
            cEm00_setState(self, 1, 3, 1);
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_0022E9E8);
#endif
