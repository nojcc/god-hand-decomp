/* sn-2.95.3-136. NON_MATCHING func_00218C48, an enemy's knock-back slide (phase 0x13).
 * Needs fp_hazard_rules "sqrt,fdivdep". Still differs from retail in register choice only:
 * step 2 loads pos into v1 and forms &tmp_ in v0 (0x2194F0..0x219528), where this swaps
 * them, and step 5 forms &tmp_ in a0 (0x219814, 0x219838), where this uses v1. */
#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/angle.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cOmbb.h"
#include "godhand/capVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/libm.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern float Turn_dest(const float *from, float cur, const float *to, float max);
extern struct cEma2 *cEmManage_findEma2Near(cEmManage *self, cVec *pos, float radius);
extern int func_0024BB68(cEm00 *self);
extern void func_0024BDA0(cEm00 *self);
extern int irand(void);

#define SLIDE_TURN      0.3926991f      /* pi/8 per frame at speed rate 1 */
#define SLIDE_FADE      0.2f            /* tint.w per frame while fading back in */
#define SLIDE_TORCH     0x3B7           /* actorId of the held torch */

/* d = *s; (operator= with this bound, then s, copied through both: retail forms &posB and
 * &unk16A0 first and stores y and z through them, 0x2194C4..0x219508). Goes into cVec.h
 * if this matches. */
#define CVEC_ASSIGN_PP(d, s)                                    \
    {                                                           \
        cVec *d_ = &(d);                                        \
        cVec *s_ = (s);                                         \
                                                                \
        if (d_ != s_) {                                         \
            d_->x = s_->x;                                      \
            d_->y = s_->y;                                      \
            d_->z = s_->z;                                      \
        }                                                       \
    }
/* a - b; (CVEC_SUB with b bound first: retail loads pos before forming &posB, 0x219660).
 * Goes into cVec.h if this matches. */
#define CVEC_SUB_BA(a, b)                                       \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* The slide's motion pair for the enemy number: emNo picks the pack slots, and
 * hitKind 14 takes the third slot of the pair as the second motion. */
#define SLIDE_MOT(self, off) EM_RES_REC(EM_RES(self), off)

/* Whether the enemy keeps its motion side through the recovery: enemy 0x221 does,
 * the others flip a coin for it. */
static __inline__ int Em_keepsSide(cEm00 *self)
{
    return self->emNo == 0x221;
}

/* Step 0 starts the slide motion picked by hitKind (1, 3 and 5; 7; the
 * rest) and the enemy number, or the held weapon's (the torch has its own),
 * and the turn time. Step 1 turns toward the slide target (unk16B0 for
 * hitKind 12, unk16A0 otherwise) and gives up (phase 8) when it is more than
 * a quarter turn away. Steps 2-3 aim at unk16A0 and play the stop motion;
 * steps 4-5 slide home toward posB at up to 10 units over three frames,
 * faded out; steps 6-7 and 8-9 fade back in while turning to the player
 * (step 9 counts unk568 down and goes back to step 2); steps 10-11 play the
 * recovery motion for 150 frames and end the reaction early (unk568 runs
 * out) or start again (slideTime left). Steps 1-9, and any other step,
 * then test the slide's end: at the target or out of slideTime, hitKind
 * picks the next phase; otherwise hitKinds 2 and 3 end it when the player
 * is close and in sight. */
__attribute__((section(".text.func_00218C48")))
void func_00218C48(cEm00 *self)
{
    cVec ret_;
    cVec tmp_;
    unsigned short sel;
    int motA, motB;
    int end;

    self->emFlags = (self->emFlags | 0x400) & ~0x8000;
    if (self->step == 0) {
        if (self->emNo < 0x223) {
            if (self->emNo >= 0x220)
                self->step = 2;
        }
    }
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->hitKind) {
        default:
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            switch (self->emNo) {
            default:
                motA = SLIDE_MOT(self, 0xC0);
                motB = SLIDE_MOT(self, 0xC4);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0xC8);
                break;
            case 0x227: case 0x228: case 0x22B: case 0x23A: case 0x24A:
                motA = SLIDE_MOT(self, 0xC0);
                motB = SLIDE_MOT(self, 0xC8);
                break;
            case 0x213: case 0x217: case 0x229: case 0x22A: case 0x24B:
                motA = SLIDE_MOT(self, 0x660);
                motB = SLIDE_MOT(self, 0x664);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x668);
                break;
            case 0x256: case 0x27E:
                motA = SLIDE_MOT(self, 0x25EC);
                motB = SLIDE_MOT(self, 0x25F0);
                break;
            case 0x202: case 0x203: case 0x216:
                if (self->stepArg != 0) {
                    motA = SLIDE_MOT(self, 0x114);
                    motB = SLIDE_MOT(self, 0x118);
                } else {
                    motA = SLIDE_MOT(self, 0x660);
                    motB = SLIDE_MOT(self, 0x664);
                }
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x668);
                break;
            case 0x242: case 0x243: case 0x244:
                motA = SLIDE_MOT(self, 0x35E4);
                motB = SLIDE_MOT(self, 0x35E8);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C:
            case 0x24E: case 0x252: case 0x25A:
                motA = SLIDE_MOT(self, 0x10C0);
                motB = SLIDE_MOT(self, 0x10C4);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x10C8);
                break;
            case 0x225: case 0x24D:
                motA = SLIDE_MOT(self, 0x3CA0);
                motB = SLIDE_MOT(self, 0x3CA4);
                break;
            case 0x278: case 0x279:
                motA = SLIDE_MOT(self, 0x1FC8);
                motB = SLIDE_MOT(self, 0x1FCC);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x1FD0);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                motA = SLIDE_MOT(self, 0x840);
                motB = SLIDE_MOT(self, 0x844);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x848);
                break;
            case 0x20C: case 0x24F:
                motA = SLIDE_MOT(self, 0x1EC4);
                motB = SLIDE_MOT(self, 0x1EC8);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x1ECC);
                break;
            case 0x250: case 0x251:
                motA = SLIDE_MOT(self, 0x1908);
                motB = SLIDE_MOT(self, 0x190C);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x1910);
                break;
            case 0x260:
                motA = SLIDE_MOT(self, 0x3050);
                motB = SLIDE_MOT(self, 0x3054);
                break;
            case 0x264:
                motA = SLIDE_MOT(self, 0x3274);
                motB = SLIDE_MOT(self, 0x3278);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                motA = SLIDE_MOT(self, 0x1578);
                motB = SLIDE_MOT(self, 0x157C);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x1580);
                break;
            case 0x241:
                motA = SLIDE_MOT(self, 0x3A18);
                motB = SLIDE_MOT(self, 0x3A1C);
                break;
            case 0x209: case 0x21F:
                motA = SLIDE_MOT(self, 0x3430);
                motB = SLIDE_MOT(self, 0x3434);
                if (self->hitKind == 0xE)
                    motB = SLIDE_MOT(self, 0x3438);
                break;
            case 0x20F:
                motA = SLIDE_MOT(self, 0xD10);
                motB = SLIDE_MOT(self, 0xD14);
                break;
            case 0x210: case 0x226:
                motA = SLIDE_MOT(self, 0xD38);
                motB = SLIDE_MOT(self, 0xD3C);
                break;
            case 0x211:
                motA = SLIDE_MOT(self, 0x2454);
                motB = SLIDE_MOT(self, 0x2458);
                break;
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = SLIDE_MOT(self, 0x2154);
                motB = SLIDE_MOT(self, 0x2158);
                break;
            case 0x223:
                motA = SLIDE_MOT(self, 0x2D54);
                motB = SLIDE_MOT(self, 0x2D58);
                break;
            case 0x265:
                motA = SLIDE_MOT(self, 0x3734);
                motB = SLIDE_MOT(self, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                motA = SLIDE_MOT(self, 0x1BD0);
                motB = SLIDE_MOT(self, 0x1BD4);
                break;
            case 0x275: case 0x276:
                motA = SLIDE_MOT(self, 0x228C);
                motB = SLIDE_MOT(self, 0x2290);
                break;
            }
            break;
        case 1: case 3: case 5:
            switch (self->emNo) {
            default:
                motA = SLIDE_MOT(self, 0xB0);
                motB = SLIDE_MOT(self, 0xB4);
                break;
            case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
            case 0x22A: case 0x24B:
                motA = SLIDE_MOT(self, 0x650);
                motB = SLIDE_MOT(self, 0x654);
                break;
            case 0x242: case 0x243: case 0x244:
                motA = SLIDE_MOT(self, 0x35D4);
                motB = SLIDE_MOT(self, 0x35D8);
                break;
            case 0x256: case 0x27E:
                motA = SLIDE_MOT(self, 0x25DC);
                motB = SLIDE_MOT(self, 0x25E0);
                break;
            case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C: case 0x21D:
            case 0x21E: case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248:
            case 0x249: case 0x24C: case 0x24E: case 0x252: case 0x25A:
                motA = SLIDE_MOT(self, 0x10B0);
                motB = SLIDE_MOT(self, 0x10B4);
                break;
            case 0x225: case 0x24D:
                motA = SLIDE_MOT(self, 0x3C90);
                motB = SLIDE_MOT(self, 0x3C94);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                motA = SLIDE_MOT(self, 0x830);
                motB = SLIDE_MOT(self, 0x834);
                break;
            case 0x278: case 0x279:
                motA = SLIDE_MOT(self, 0x1FB8);
                motB = SLIDE_MOT(self, 0x1FBC);
                break;
            case 0x250: case 0x251:
                motA = SLIDE_MOT(self, 0x18F8);
                motB = SLIDE_MOT(self, 0x18FC);
                break;
            case 0x260:
                motA = SLIDE_MOT(self, 0x3040);
                motB = SLIDE_MOT(self, 0x3044);
                break;
            case 0x264:
                motA = SLIDE_MOT(self, 0x3274);
                motB = SLIDE_MOT(self, 0x3278);
                break;
            case 0x20C: case 0x24F:
                motA = SLIDE_MOT(self, 0x1EB4);
                motB = SLIDE_MOT(self, 0x1EB8);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                motA = SLIDE_MOT(self, 0x1568);
                motB = SLIDE_MOT(self, 0x156C);
                break;
            case 0x241:
                motA = SLIDE_MOT(self, 0x3A08);
                motB = SLIDE_MOT(self, 0x3A0C);
                break;
            case 0x209: case 0x21F:
                motA = SLIDE_MOT(self, 0x3420);
                motB = SLIDE_MOT(self, 0x3424);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271:
            case 0x272: case 0x273: case 0x274:
                motA = SLIDE_MOT(self, 0xD00);
                motB = SLIDE_MOT(self, 0xD04);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                motA = SLIDE_MOT(self, 0x1BC8);
                motB = SLIDE_MOT(self, 0x1BCC);
                break;
            case 0x223:
                motA = SLIDE_MOT(self, 0x2D48);
                motB = SLIDE_MOT(self, 0x2D4C);
                break;
            case 0x275: case 0x276:
                motA = SLIDE_MOT(self, 0x227C);
                motB = SLIDE_MOT(self, 0x2280);
                break;
            case 0x265:
                motA = SLIDE_MOT(self, 0x3734);
                motB = SLIDE_MOT(self, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            }
            break;
        case 7:
            switch (self->emNo) {
            default:
                motA = SLIDE_MOT(self, 0x114);
                motB = SLIDE_MOT(self, 0x118);
                break;
            case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
            case 0x22A: case 0x24B:
                motA = SLIDE_MOT(self, 0x114);
                motB = SLIDE_MOT(self, 0x118);
                break;
            case 0x256: case 0x27E:
                motA = SLIDE_MOT(self, 0xC0);
                motB = SLIDE_MOT(self, 0xC4);
                break;
            case 0x242: case 0x243: case 0x244:
                motA = SLIDE_MOT(self, 0x35E4);
                motB = SLIDE_MOT(self, 0x35E8);
                break;
            case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x22C:
            case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C:
            case 0x24E: case 0x252: case 0x25A:
                motA = SLIDE_MOT(self, 0x10C0);
                motB = SLIDE_MOT(self, 0x10C4);
                break;
            case 0x225: case 0x24D:
                motA = SLIDE_MOT(self, 0x3CA0);
                motB = SLIDE_MOT(self, 0x3CA4);
                break;
            case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
            case 0x246: case 0x247:
                motA = SLIDE_MOT(self, 0x840);
                motB = SLIDE_MOT(self, 0x844);
                break;
            case 0x278: case 0x279:
                motA = SLIDE_MOT(self, 0x1FC8);
                motB = SLIDE_MOT(self, 0x1FCC);
                break;
            case 0x20C: case 0x24F:
                motA = SLIDE_MOT(self, 0x1EC4);
                motB = SLIDE_MOT(self, 0x1EC8);
                break;
            case 0x250: case 0x251:
                motA = SLIDE_MOT(self, 0x1908);
                motB = SLIDE_MOT(self, 0x190C);
                break;
            case 0x260:
                motA = SLIDE_MOT(self, 0x3050);
                motB = SLIDE_MOT(self, 0x3054);
                break;
            case 0x264:
                motA = SLIDE_MOT(self, 0x3274);
                motB = SLIDE_MOT(self, 0x3278);
                break;
            case 0x265:
                motA = SLIDE_MOT(self, 0x3734);
                motB = SLIDE_MOT(self, 0x3738);
                if (self->unk744 != 0)
                    ForwardAnimParamPairByIndex_27EA50(self->unk744, 4);
                break;
            case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
                motA = SLIDE_MOT(self, 0x1578);
                motB = SLIDE_MOT(self, 0x157C);
                break;
            case 0x241:
                motA = SLIDE_MOT(self, 0x3A18);
                motB = SLIDE_MOT(self, 0x3A1C);
                break;
            case 0x209: case 0x21F:
                motA = SLIDE_MOT(self, 0x3430);
                motB = SLIDE_MOT(self, 0x3434);
                break;
            case 0x20F:
                motA = SLIDE_MOT(self, 0xD10);
                motB = SLIDE_MOT(self, 0xD14);
                break;
            case 0x210: case 0x226:
                motA = SLIDE_MOT(self, 0xD38);
                motB = SLIDE_MOT(self, 0xD3C);
                break;
            case 0x211:
                motA = SLIDE_MOT(self, 0x2454);
                motB = SLIDE_MOT(self, 0x2458);
                break;
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                motA = SLIDE_MOT(self, 0x2154);
                motB = SLIDE_MOT(self, 0x2158);
                break;
            case 0x220: case 0x221: case 0x222:
                /* (cObj *): the enemy is the sound's object; it starts with cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0xA, (cObj *)self,
                                   0, 0, 0, 0);
                motA = SLIDE_MOT(self, 0x1BD0);
                motB = SLIDE_MOT(self, 0x1BD4);
                break;
            case 0x223:
                motA = SLIDE_MOT(self, 0x2D54);
                motB = SLIDE_MOT(self, 0x2D58);
                break;
            case 0x275: case 0x276:
                motA = SLIDE_MOT(self, 0x228C);
                motB = SLIDE_MOT(self, 0x2290);
                break;
            }
            break;
        }
        if (self->unk6EC != 0) {
            motA = SLIDE_MOT(self, 0x4B8);
            motB = SLIDE_MOT(self, 0x4BC);
            if (self->unk6EC->base.actorId == SLIDE_TORCH) {
                motA = SLIDE_MOT(self, 0x4F4);
                motB = SLIDE_MOT(self, 0x4F8);
            }
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, sel, 0);
        self->timerA = 90;
        self->step++;
        /* fall through */
    case 1:
        {
            float d;

            if (self->hitKind == 0xC)
                d = Turn_dest(&self->pos->x, self->rot.y, &self->unk16B0.x, 3.14159274f);
            else
                d = Turn_dest(&self->pos->x, self->rot.y, &self->unk16A0.x, 3.14159274f);
            if (d < 0.0f)
                d = -d;
            if (d > 1.57079637f) {
                self->phase = 8;
                self->stepArg = 1;
                self->emFlags2 |= 1;
                self->mode = 0;
                self->step = 0;
            } else if (self->hitKind == 0xC) {
                /* (cGameObj *): the enemy starts with cGameObj's fields. */
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16B0,
                                    self->speedRate * SLIDE_TURN);
            } else {
                /* (cGameObj *): the enemy starts with cGameObj's fields. */
                cGameObj_SetTgtTurn((cGameObj *)self, &self->unk16A0,
                                    self->speedRate * SLIDE_TURN);
            }
        }
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        CVEC_ASSIGN_PP(self->posB, &self->unk16A0);
        CVEC_ASSIGN_PP(self->unk5E0, &self->unk16A0);
        CVEC_SUB_BA(&self->posB, self->pos);
        cVec_copy3(&self->home, &ret_);
        self->tint.w = 1.0f;
        self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, SLIDE_MOT(self, 0x1BE8), SLIDE_MOT(self, 0x1BEC), 2, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 3:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        if (moveMotion(self) != 0)
            self->step++;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            float len;

            self->tint.w = 0.0f;
            self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
            /* (cObj *): the enemy is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                               0, 0, 0, 0);
            CVEC_SUB_BA(&self->posB, self->pos);
            cVec_copy3(&self->home, &ret_);
            self->home.y = 0.0f;
            len = sqrtf(capVu0LengthSq(&self->home));
            if (10.0f < len)
                len = 10.0f;
            /* home = home's unit vector, through the return slot */
            cVec_unitOf(&tmp_, &self->home);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            cVec_copy3(&self->home, &ret_);
            CVEC_MUL_SCALAR(self->home, len);
            self->timer = 3.0f;
            CVEC_MUL_SCALAR(self->home, 1.0f / 3.0f);
            self->step++;
        }
        /* fall through */
    case 5:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        moveMotion(self);
        {
            float s = self->speedRate;
            cVec *t = &tmp_;    /* reloaded through t, as in 0025d0b8.c */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            VU0_VSCALE_XYZ_MEM(&tmp_, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f)
            self->step++;
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        if (!Em_keepsSide(self)) {
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
            sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        }
        func_002A8578(self, SLIDE_MOT(self, 0x1BF0), SLIDE_MOT(self, 0x1BF4), 2, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 7:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * SLIDE_TURN);
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * SLIDE_FADE;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (moveMotion(self) != 0) {
            if (func_00262AA8(self) != 0)
                break;
            self->step++;
        }
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 8:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, SLIDE_MOT(self, 0x1BC0), SLIDE_MOT(self, 0x1BC4), 0xA, 0.0f, sel, 0);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            self->unk568 = 30;
            break;
        case 2:
            self->unk568 = 20;
            break;
        case 3:
            self->unk568 = 10;
            break;
        case 4:
            self->unk568 = 10;
            break;
        case 5:
            self->unk568 = 5;
            break;
        }
        if (irand() & 1)
            self->unk568 = 30;
        if (self->playerDist < 4.0f)
            self->unk568 = 15;
        self->step++;
        /* fall through */
    case 9:
        self->emFlags |= 0x8000000;
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                            self->speedRate * 0.19634955f);
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->tint.w += self->speedRate * SLIDE_FADE;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (--self->unk568 <= 0)
            self->step = 2;
        break;
    case 10:
        self->emFlags = (self->emFlags | 2) & ~0x8000;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            motA = SLIDE_MOT(self, 0x98);
            motB = SLIDE_MOT(self, 0x9C);
            break;
        case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229:
        case 0x22A: case 0x24B:
            motA = SLIDE_MOT(self, 0x648);
            motB = SLIDE_MOT(self, 0x64C);
            break;
        case 0x242: case 0x243: case 0x244:
            motA = SLIDE_MOT(self, 0x35CC);
            motB = SLIDE_MOT(self, 0x35D0);
            break;
        case 0x256: case 0x27E:
            motA = SLIDE_MOT(self, 0x25AC);
            motB = SLIDE_MOT(self, 0x25B0);
            break;
        case 0x214: case 0x215: case 0x21A: case 0x21B: case 0x21C: case 0x21D:
        case 0x21E: case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248:
        case 0x249: case 0x24C: case 0x24E: case 0x25A:
            motA = SLIDE_MOT(self, 0x10A8);
            motB = SLIDE_MOT(self, 0x10AC);
            break;
        case 0x225: case 0x24D:
            motA = SLIDE_MOT(self, 0x3C88);
            motB = SLIDE_MOT(self, 0x3C8C);
            break;
        case 0x252:
            motA = SLIDE_MOT(self, 0x24EC);
            motB = SLIDE_MOT(self, 0x24F0);
            break;
        case 0x20A: case 0x20B: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247:
            motA = SLIDE_MOT(self, 0x828);
            motB = SLIDE_MOT(self, 0x82C);
            break;
        case 0x278: case 0x279:
            motA = SLIDE_MOT(self, 0x1FB0);
            motB = SLIDE_MOT(self, 0x1FB4);
            break;
        case 0x20C: case 0x24F:
            motA = SLIDE_MOT(self, 0x1EAC);
            motB = SLIDE_MOT(self, 0x1EB0);
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
            motA = SLIDE_MOT(self, 0x1560);
            motB = SLIDE_MOT(self, 0x1564);
            break;
        case 0x241:
            motA = SLIDE_MOT(self, 0x3A00);
            motB = SLIDE_MOT(self, 0x3A04);
            break;
        case 0x209: case 0x21F:
            motA = SLIDE_MOT(self, 0x3418);
            motB = SLIDE_MOT(self, 0x341C);
            break;
        case 0x250: case 0x251:
            motA = SLIDE_MOT(self, 0x18F0);
            motB = SLIDE_MOT(self, 0x18F4);
            break;
        case 0x260:
            motA = SLIDE_MOT(self, 0x3038);
            motB = SLIDE_MOT(self, 0x303C);
            break;
        case 0x264:
            motA = SLIDE_MOT(self, 0x326C);
            motB = SLIDE_MOT(self, 0x3270);
            break;
        case 0x265:
            motA = SLIDE_MOT(self, 0x3724);
            motB = SLIDE_MOT(self, 0x3728);
            if (self->unk744 != 0)
                ForwardAnimParamPairByIndex_27EA50(self->unk744, 0);
            break;
        case 0x20F: case 0x210: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            motA = SLIDE_MOT(self, 0xCF8);
            motB = SLIDE_MOT(self, 0xCFC);
            break;
        case 0x211:
            motA = SLIDE_MOT(self, 0x244C);
            motB = SLIDE_MOT(self, 0x2450);
            break;
        case 0x220: case 0x221: case 0x222:
            motA = SLIDE_MOT(self, 0x1BC0);
            motB = SLIDE_MOT(self, 0x1BC4);
            break;
        case 0x223:
            motA = SLIDE_MOT(self, 0x2D38);
            motB = SLIDE_MOT(self, 0x2D3C);
            break;
        case 0x275: case 0x276:
            motA = SLIDE_MOT(self, 0x2274);
            motB = SLIDE_MOT(self, 0x2278);
            break;
        }
        if (self->unk6EC != 0) {
            motA = SLIDE_MOT(self, 0x44C);
            motB = SLIDE_MOT(self, 0x450);
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, sel, 0);
        self->unk568 = 150;
        self->step++;
        /* fall through */
    case 11:
        /* (cGameObj *): the enemy starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        self->emFlags |= 0x400;
        moveMotion(self);
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (--self->unk568 >= 0) {
            if (self->slideTime > 0.0f)
                self->step = 0;
        } else {
            self->emFlags2 |= 1;
            func_002705D8(self);
        }
        return;
    }
    end = 0;
    if (capVu0MagnitudeSqXZ(&self->unk16B0.x, &self->pos->x) < 1.0f) {
        float dy = self->unk16B0.y - self->pos->y;

        dy = absf(dy);
        if (dy < 1.0f)
            end = 1;
    }
    if (self->slideTime <= 0.0f)
        end = 2;
    if (end != 0) {
        self->slideTime = 0.0f;
        switch (self->hitKind) {
        case 4: case 5: case 12:
            {
                int arg = self->stepArg;    /* stored back: retail rewrites it */

                self->phase = 0x13;
                self->stepArg = arg;
                self->step = 10;
                self->mode = 0;
            }
            return;
        case 6:
            self->phase = 3;
            self->emFlags &= ~2u;
            self->mode = 0;
            self->step = 0;
            self->stepArg = 0;
            break;
        case 8:
            if (end == 1) {
                cEm00_setState(self, 0, 0x73, 0);
                break;
            }
            self->emFlags2 |= 1;
            func_002705D8(self);
            return;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
        case 14:
            self->emFlags2 |= 1;
            func_002705D8(self);
            return;
        case 9:
            if (self->emNo == 0x20A || self->emNo == 0x245) {
                cEm00_setState(self, 0, 0x66, 2);
                break;
            }
            {
                int arg = self->stepArg;

                self->phase = 0x13;
                self->stepArg = arg;
                self->step = 10;
                self->mode = 0;
            }
            return;
        case 10:
            switch (self->emNo) {
            default:
                {
                    int arg = self->stepArg;

                    self->phase = 0x13;
                    self->stepArg = arg;
                    self->step = 10;
                    self->mode = 0;
                }
                return;
            case 0x20F: case 0x210: case 0x211: case 0x226:
            case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
                self->emFlags &= ~0x20000000;
                self->unk1650 = 4;
                cEm00_setState(self, 0, 1, 0);
                break;
            }
            break;
        case 11:
            self->emFlags &= ~0x20000000;
            cEm00_setState(self, 0, 0x14, 0);
            break;
        case 13:
            if (end == 1) {
                cOmbb *bb = func_002948C8(&D_005864F0, self->unk17B1);

                if (bb != 0 && self->unk6EC != 0 && cOmbb_ckFire(bb) == 0
                    && self->unk6EC->base.actorId == SLIDE_TORCH) {
                    cEm00_setState(self, 0, 0x85, 0);
                    break;
                }
            }
            func_002705D8(self);
            return;
        case 15: case 16:
            self->emFlags &= ~0x20000000;
            if (cEmManage_findEma2Near(&D_005864F0, self->pos, 3.0f) == 0) {
                func_002705D8(self);
                return;
            }
            cEm00_setState(self, 0, 0x71, 1);
            break;
        }
        return;
    }
    /* (unsigned int): retail tests the kind unsigned (sltiu) */
    if ((unsigned int)self->hitKind < 4) {
        if ((unsigned int)self->hitKind >= 2 && self->playerDist < 25.0f) {
            /* the line test's two points are the shared vector temporaries */
            cVec *from = &ret_;

            CVEC_ZERO(ret_);
            CVEC_ZERO(tmp_);
            cVec_copy3(from, self->pos);
            CVEC_ASSIGN(tmp_, Getplayer()->pos);
            ret_.y += 0.5f;
            tmp_.y += 0.5f;
            if (ChkLine(&ret_, &tmp_, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 0) {
                self->slideTime = 0.0f;
                self->emFlags |= 2;
                self->emFlags2 |= 1;
                func_002705D8(self);
            }
        }
    }
    if (func_0024BB68(self) == 0)
        func_0024BDA0(self);
}
#else
INCLUDE_ASM("asm/nonmatching", func_00218C48);
#endif
