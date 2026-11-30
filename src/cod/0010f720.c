/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/gameWork.h"
#include "godhand/pl00.h"
#include "godhand/motion.h"

static __inline__ int motionBlock_at(void *pack, int off)
{
    return *(int *)((char *)pack + off) + (int)pack;
}

extern void InvokeVirtualAtField214AndForward_124E68(char *a0, float f12);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern float capVu0MagnitudeXZ(void *a0, void *a1);
extern float capVu0MagnitudeSqXZ(void *a0, void *a1);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void func_0010A438(void *a0);
extern int func_00123938(void *a0, int a1);
extern void func_00124EC0(void *a0);
extern void func_002DB7A8(void);
extern int cGameObj_isDownedEnemy(cGameObj *self, cGameObj *target);
#include "godhand/cSnd.h"

/* The player's rush punch. Mashing the punch buttons raises the rush level
 * (stateWork[1], 0 to 5), which picks a faster motion for the next round;
 * stateWork[0] counts frames between presses, stateWork[2] is the press
 * window and stateWork[3] the countdown to the shout. */
__attribute__((section(".text.func_0010F720")))
void func_0010F720(pl00 *self)
{
    int lim;
    cGameObj *target;

    switch (self->base.step) {
    case 0:
        self->comboSlot = 0;
        self->comboSet = 0;
        Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, (int)(self->unk600 * 5.0f), 0x1A, 0x2B, 0, 0xA);
        Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, (int)(self->unk600 * 5.0f), 0x1A, 0x2B, 0, 0xA);
        self->unk1684 = 0;
        func_002A8578(self, motionBlock_at(self->base.pack, 0x1E0), motionBlock_at(self->base.pack, 0x1E4), 3, 0.0f, 0, 0);
        self->unk15B0 = 0;
        self->stepCount = 0;
        self->unk15B8 = 0;
        self->unk1588 = 0.0f;
        target = self->held;
        if (target != 0) {
            cVec *pos = self->base.pos;
            float dist = capVu0MagnitudeXZ(pos, cGameObj_vt(target)->getPos((char *)target + cGameObj_vt(target)->getPosDelta)) - 0.5f;

            if (dist > 0.0f && dist < 2.5f)
                self->unk1588 = dist * 0.15f;
        }
        self->unk15BC = 90;
        self->base.step++;
        /* fallthrough */
    case 1:
        func_002DB7A8();
        if (self->held != 0)
            self->unk648 = 30;
        InvokeVirtualAtField214AndForward_124E68((char *)self, 0.1308997f);
        if (moveMotion(self) != 0) {
            target = self->held;
            if (target != 0 && self->unk15B8 > 0 && cGameObj_isDownedEnemy((cGameObj *)self, target) != 0)
                self->base.step = 2;
            else
                self->base.step = 4;
        }
        self->base.nullSpeed.z += self->unk1588;
        self->unk1588 *= 0.9f;
        target = self->held;
        if (target != 0) {
            cVec *pos = self->base.pos;

            if (capVu0MagnitudeSqXZ(pos, cGameObj_vt(target)->getPos((char *)target + cGameObj_vt(target)->getPosDelta)) < 0.64000005f)
                self->base.nullSpeed.z = 0.0f;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        self->comboSlot = 0;
        self->comboSet = 0;
        Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 5, 0x1A, 0x2B, 0, 0xA);
        Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 5, 0x1A, 0x2B, 0, 0xA);
        self->unk1684 = 0;
        {
        int start;
        int end;

        if (self->unk61F != 0) {
            if (self->unk608 > 1.5707964f) {
                start = motionBlock_at(self->base.pack, 0x254);
                switch (self->stepCount) {
                case 0: default: end = motionBlock_at(self->base.pack, 0x258); break;
                case 1: end = motionBlock_at(self->base.pack, 0x25C); break;
                case 2: end = motionBlock_at(self->base.pack, 0x260); break;
                case 3: end = motionBlock_at(self->base.pack, 0x264); break;
                case 4: end = motionBlock_at(self->base.pack, 0x268); break;
                case 5: end = motionBlock_at(self->base.pack, 0x26C); break;
                }
            } else {
                start = motionBlock_at(self->base.pack, 0x238);
                switch (self->stepCount) {
                case 0: default: end = motionBlock_at(self->base.pack, 0x23C); break;
                case 1: end = motionBlock_at(self->base.pack, 0x240); break;
                case 2: end = motionBlock_at(self->base.pack, 0x244); break;
                case 3: end = motionBlock_at(self->base.pack, 0x248); break;
                case 4: end = motionBlock_at(self->base.pack, 0x24C); break;
                case 5: end = motionBlock_at(self->base.pack, 0x250); break;
                }
            }
        } else {
            start = motionBlock_at(self->base.pack, 0x1E8);
            switch (self->stepCount) {
            case 0: default: end = motionBlock_at(self->base.pack, 0x1EC); break;
            case 1: end = motionBlock_at(self->base.pack, 0x1F0); break;
            case 2: end = motionBlock_at(self->base.pack, 0x1F4); break;
            case 3: end = motionBlock_at(self->base.pack, 0x1F8); break;
            case 4: end = motionBlock_at(self->base.pack, 0x1FC); break;
            case 5: end = motionBlock_at(self->base.pack, 0x200); break;
            }
        }
        func_002A8578(self, start, end, 3, 0.0f, 0, 0);
        }
        self->base.step++;
        /* fallthrough */
    case 3:
        func_002DB7A8();
        func_00124EC0(self);
        if (self->held != 0)
            self->unk648 = 30;
        InvokeVirtualAtField214AndForward_124E68((char *)self, 0.1308997f);
        if (moveMotion(self) != 0) {
            if (self->unk15B8 > 0)
                self->base.step = 2;
            else
                self->base.step = 4;
            if (self->held == 0 || cGameObj_isDownedEnemy((cGameObj *)self, self->held) == 0)
                self->base.step = 4;
        }
        self->base.seqFlags |= 0x40;
        break;
    case 4:
        pl00_clearMotionCam(self, 0, 0);
        func_002A8578(self, motionBlock_at(self->base.pack, 0x204), motionBlock_at(self->base.pack, 0x208), 3, 0.0f, 0, 0);
        self->unk15BC = 0;
        self->base.step++;
        /* fallthrough */
    case 5:
        if (moveMotion(self) != 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_0010A438(self);
    if (self->unk15B8 != 0)
        self->unk15B8--;
    self->unk15B0++;
    if (D_007474A0.padBtn & 0xF0) {
        switch (self->stepCount) {
        case 0: default: lim = 999; break;
        case 1: lim = 6; break;
        case 2: lim = 5; break;
        case 3: lim = 4; break;
        case 4: lim = 3; break;
        case 5: lim = 2; break;
        }
        if (self->unk15B0 < lim)
            self->stepCount++;
        if (lim < self->unk15B0)
            self->stepCount--;
        if (self->stepCount < 0)
            self->stepCount = 0;
        if (self->stepCount >= 6)
            self->stepCount = 5;
        self->unk15B0 = 0;
        self->unk15B8 = 10;
    } else if (self->unk15B8 <= 0) {
        self->unk15B8 = 5;
        if (--self->stepCount < 0)
            self->stepCount = 0;
    }
    if (func_00123938(self, 1) != 0) {
        pl00_clearMotionCam(self, 0, 0);
        return;
    }
    if (self->unk15BC != 0 && --self->unk15BC == 0)
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xDA, (cObj *)self, 0, 0, 0, 0);
}
