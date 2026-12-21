/* sn-2.95.3-136 matched TU. */
/* C++ for the frame: step 9's ret and tmp reuse step 8's StepFrame slots at 0x40 and 0x50
 * (0x240288..0x2402A0, 0x2403A0..0x2403B0). */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"

/* a - b is built in tmp and returned in ret, then assigned with operator='s self check
 * (0x23FD60..0x23FD9C). */
typedef struct StepFrame {
    cVec ret;
    cVec tmp;
} StepFrame;

/* The motion record pair at pack offsets a and b. */
#define PICK_MOTION(obj, ra, rb, a, b) \
    { (ra) = EM_RES_REC(EM_RES(obj), a); (rb) = EM_RES_REC(EM_RES(obj), b); }

/* The pointer at 0x3BF56C in the table D_003BF1C8 (2BBF80.data.s:4701). On entry v is zeroed
 * (0x23FAAC), stepArg sets hitFlash to 3 (0x23FABC), and step 0 becomes step 6 for enemies
 * 0x220..0x222 (0x23FAD8..0x23FAF4); step 12 and up returns (0x23FB00).
 * Step 0 starts the first motion pair for the enemy number (0x23FB20..0x23FC08); step 1 sets
 * unk617 and moves on when the motion ends (0x23FC0C, 0x240220).
 * Step 2 starts the second pair, without its second record when stepArg is set (0x23FCF8),
 * sets unk590 to unk6D0 plus (0, 0, -1.2) turned by unk6E0, less pos (0x23FD08..0x23FD9C), and
 * the timers from its height (0x23FDA0..0x23FDE8). Step 3 moves pos up by timer2 and along
 * unk590 / 10 (0x23FE10..0x23FEE8); when timer2 runs out, with stepArg it lifts pos to
 * unk6D0.y if below and goes to step 4 (0x23FF2C..0x23FF60), else a line from posA, 0.5 up, to
 * pos that hits puts pos on the hit and goes to step 4 (0x23FF64..0x240024); until then it sets
 * unk617 (0x240028).
 * Step 4 starts the third pair like step 2 (0x24010C). Step 5, at the motion's end: with
 * stepArg and unk1650 12 the action becomes 0x78 (0x240158..0x240180), else func_002705D8
 * (0x240184).
 * Step 6 starts the motion at 0x1BE8 with sound 10 (0x240194..0x24020C); step 7 holds hitFlash
 * at 3 (0x24021C) and moves on at the motion's end. Step 8 makes the enemy see-through at
 * alpha 0 and sets unk580 to a third of unk6D0 less pos, with timer 3 and sound 0x21
 * (0x240264..0x240340); step 9 moves pos by unk580 until the
 * timer runs out, then puts it on unk6D0 (0x240344..0x240438). Step 10 starts the motion at
 * 0x1BF0 (0x24043C); step 11 raises alpha by 0.2 a frame to 1, where see-through ends
 * (0x24047C..0x2404CC), and calls func_002705D8 at the motion's end (0x240504). */
__attribute__((section(".text.func_0023FA88")))
void func_0023FA88(cEm00 *self)
{
    cVec v;
    int recA;
    int recB;
    unsigned short sel;

    VU0_SQC2_VF0_MEM(&v, 0);
    if (self->stepArg != 0)
        self->hitFlash = 3.0f;
    if (self->step == 0 && self->emNo < 0x223 && self->emNo >= 0x220)
        self->step = 6;
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0xF4, 0xF8)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x874, 0x878)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x1954, 0x1958)
            break;
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x1954, 0x1958)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD50, 0xD54)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15AC, 0x15B0)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15AC, 0x15B0)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x10FC, 0x1100)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E14, 0x2E18)
            break;
        }
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->step++;
    case 1:
        self->unk617 = 1;
        if (moveMotion(self))
            self->step++;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0xFC, 0x100)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x87C, 0x880)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x195C, 0x1960)
            break;
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x195C, 0x1960)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD58, 0xD5C)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15B4, 0x15B8)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15B4, 0x15B8)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x1104, 0x1108)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E1C, 0x2E20)
            break;
        }
        if (self->stepArg != 0)
            recB = 0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        {
            float m[16] __attribute__((aligned(16)));
            StepFrame f;
            cVec *p;

            MtxInitRotY(m, self->unk6E0);
            p = &v;     /* retail keeps &v in $s0 from here (0x23FD24) */
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.2f;
            sceVu0ApplyMatrix(p, m, p);
            VU0_VADD_XYZ_IP(&v, 0, &self->unk6D0);
            {
                cVec *a = p;
                cVec *b = self->pos;
                cVec *r = &f.ret;

                VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, a, b);
                VU0_LQC2(4, &f.tmp, 0);
                VU0_SQC2_MEM(4, &f.ret, 0);
                /* r is never 0 and the test folds away; it binds &f.ret in $a0 before the
                 * sub (0x23FD5C) for the self check at 0x23FD84. With the copy written out
                 * against r, as CVEC_SET_SUB does, 4 words differ here. */
                if (r != 0)
                    cVec_copy3(&self->unk590, &f.ret);
            }
        }
        {
            float t = (self->unk590.y + 0.5f) * 0.007352941f;   /* 1/136, 0x23FDAC */

            self->unk590.y = 0.0f;
            self->rot.y = self->unk6E0;
            self->step++;
            self->timer = t;
            self->timer2 = t * 16.0f;
        }
    case 3:
        self->emFlags |= 0x20000 | EMFLAG_ARMOR;
        self->emFlags |= EMFLAG_NO_SOLID;
        moveMotion(self);
        self->pos->y += self->timer2 * self->speedRate;
        {
            float t0 = self->timer;     /* loaded before speedRate, 0x23FE40 */
            float s = self->speedRate;  /* reused by the scale at 0x23FE8C */
            float k = 0.1f;
            cVec b;
            cVec a;
            cVec tmp;
            cVec *t = &tmp;

            self->timer2 -= t0 * s;
            {
                cVec *s_ = &self->unk590;

                VU0_LQC2(4, s_, 0);
                VU0_SQC2_MEM(4, &tmp, 0);
            }
            VU0_VSCALE_XYZ_MEM(&tmp, 0, k);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &a, 0);
            {
                cVec *s_ = &a;

                VU0_LQC2(4, s_, 0);
                VU0_SQC2_MEM(4, &tmp, 0);
            }
            VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &b, 0);
            cVec_copy3(&v, &b);
        }
        VU0_VADD_XYZ_IP(self->pos, 0, &v);
        VU0_VSUB_XYZ_IP(&self->unk590, 0, &v);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.2f);
        if (self->timer2 <= 0.0f) {
            if (self->stepArg != 0) {
                if (self->pos->y < self->unk6D0.y) {
                    self->pos->y = self->unk6D0.y;
                    self->step = 4;
                }
                return;
            }
            {
                cVec from;
                cVec to;
                cVec hit;

                VU0_SQC2_VF0_MEM(&from, 0);
                VU0_SQC2_VF0_MEM(&to, 0);
                VU0_SQC2_VF0_MEM(&hit, 0);
                cVec_copy3(&from, &self->posA);
                cVec_copy3(&to, self->pos);
                from.y += 0.5f;
                if (ChkLine(&from, &to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                    self->pos->y = hit.y;
                    self->step = 4;
                }
            }
            return;
        }
        self->unk617 = 1;
        return;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0x10C, 0x110)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x88C, 0x890)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x196C, 0x1970)
            break;
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x196C, 0x1970)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD68, 0xD6C)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15C4, 0x15C8)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15C4, 0x15C8)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x1114, 0x1118)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E24, 0x2E28)
            break;
        }
        if (self->stepArg != 0)
            recB = 0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->step++;
    case 5:
        if (self->stepArg != 0) {
            self->emFlags |= 0x20000 | EMFLAG_ARMOR;
            self->emFlags |= EMFLAG_NO_SOLID;
        }
        if (moveMotion(self)) {
            if (self->stepArg != 0 && self->unk1650 == 12) {
                self->mode = 0;     /* retail's store order, 0x240170..0x240180 */
                self->phase = 0x78;
                self->step = 0;
                self->stepArg = 0;
                return;
            }
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BE8), EM_RES_REC(EM_RES(self), 0x1BEC),
                      3, 0.0f, sel, 0);
        /* (cObj *): the enemy starts with cObj's fields. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 10, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 7:
        self->hitFlash = 3.0f;
        if (moveMotion(self))
            self->step++;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 8:
        self->tint.w = 0.0f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->rot.y = self->unk6E0;
        {
            StepFrame f;
            cVec *a = &self->unk6D0;
            cVec *b = self->pos;
            cVec *r = &f.ret;

            VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, a, b);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            /* As in step 2: &f.ret in $a1 (0x240288) for the self check at 0x2402B4. */
            if (r != 0)
                cVec_copy3(&self->unk580, &f.ret);
        }
        VU0_VSCALE_XYZ_MEM(&self->unk580, 0, 0.33333334f);
        self->timer = 3.0f;
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 9:
        self->emFlags |= 0x8000000 | EMFLAG_ARMOR;
        self->emFlags |= 0x20000;
        self->hitFlash = 3.0f;
        self->emFlags |= EMFLAG_NO_SOLID;
        moveMotion(self);
        {
            cVec ret;
            cVec tmp;
            float s = self->speedRate;
            cVec *t = &tmp;

            {
                cVec *s_ = &self->unk580;

                VU0_LQC2(4, s_, 0);
                VU0_SQC2_MEM(4, &tmp, 0);
            }
            VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &ret, 0);
            {
                cVec *d = &v;

                if (d != &ret) {
                    d->x = ret.x;
                    d->y = ret.y;
                    d->z = ret.z;
                }
            }
        }
        VU0_VADD_XYZ_IP(self->pos, 0, &v);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            cVec_copy3(self->pos, &self->unk6D0);
            self->step++;
        }
        return;
    case 10:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BF0), EM_RES_REC(EM_RES(self), 0x1BF4),
                      3, 0.0f, sel, 0);
        self->step++;
    case 11:
        self->tint.w += self->speedRate * 0.2f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        if (1.0f < self->tint.w) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (self->stepArg != 0) {
            self->emFlags |= 0x20000 | EMFLAG_ARMOR;
            self->emFlags |= EMFLAG_NO_SOLID;
        }
        if (moveMotion(self))
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    default:
        return;
    }
}

}
