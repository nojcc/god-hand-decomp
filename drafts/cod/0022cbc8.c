/* sn-2.95.3-136 */
/* func_0022CBC8: a paired enemy's joint attack, run on the step byte (0x2F6) through table
 * D_00438CF0 (0x22CC94). Retail lists it at 0x3BF3AC beside func_0022C3F8.
 * - Sets emFlags2 bit 0x4 (0x22CC08). The partner is D_005864F0.unk560[1] for emNo 0x214,
 *   otherwise unk560[0] (0x22CBFC); flag is set while the partner's mode is 0 and phase 0x3B
 *   (0x22CC38). Step 11 goes to 12 once D_005864F0.unk5A2 is set (0x22CC78).
 * - Step 0 (0x22CCB0) starts motion 0x10C0 with a sound and a 150 timer; step 1 (0x22CD34)
 *   turns toward unk580 and goes on when within 1 of it; the timer running out or no
 *   partner ends the attack through func_002705D8.
 * - Steps 2 and 3 (0x22CDDC, 0x22CE44) mark this side in unk5A3 and face the partner for 90
 *   frames, going on once unk5A0 is set (0x22CEC0). Steps 4 and 5 (0x22CED4, 0x22CF10) wait
 *   16 frames on game level 5, otherwise 45.
 * - Step 6 (0x22CFA4) aims unk590 at a point beside the partner, turned by its yaw; step 7
 *   (0x22D0DC) moves a tenth of the rest each frame until unk5A1 is set (0x22D1C0), marking
 *   this side in unk5A4 at each motion end.
 * - Step 8 (0x22D21C) snaps pos onto the partner; steps 9 and 11 (0x22D2F0, 0x22D394) play
 *   on, and drop back to mode 1, phase 3 while flag is clear. Step 10 (0x22D344) starts
 *   motion 0x1AC8; step 11 speeds it up to twice the partner's rate.
 * - Step 12 (0x22D4B0) takes D_005864F0.unk59C as yaw, turns toward the player and sets
 *   unk590 to a push of 1, or 2 on game level 5 (table D_00438D40, 0x22D558); steps 13 and
 *   15 (0x22D618, 0x22D75C) turn by 0.3 of the angle left and move by unk590 each frame,
 *   both scaled by speedRate, step 13 only with seqFlags bit 0x10. Step 14 (0x22D714) gives
 *   step 15 25 frames.
 * - Step 16 (0x22D880) starts motion 0x1AE8; step 17 (0x22D8B8) ends the attack.
 * - seqFlags bit 0x20 turns its collision off (0x22D8F4).
 * The unk590 copies use cVec_copy3: retail loads x and y, stores them, then loads and stores
 * z (0x22D0AC..0x22D0BC, 0x22D5F4..0x22D608), which CVEC_ASSIGN_ARG doesn't give.
 * What differs from retail: the two mask constants load as dli instead of lui/ori
 * (0x22CC3C, 0x22CC44); Turn_dest's arguments are scheduled differently (0x22D4F4); &m is
 * kept in a register across the level switch (0x22D514..0x22D558); and step 15's two update
 * calls swap their delay slots (0x22D778). */
#include "include_asm.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmWrap.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

#ifdef NON_MATCHING

/* Main declares it locally the same way (src/cod/001cb030.c:7); no header has it. */
extern void SetMotionStep(void *a0, float f);

/* Retail reads mode, phase, step and the step argument as one ld (0x22CC38), as
 * func_0022C3F8 does (src/cod/0022c3f8.c:79); cEmActor names none of them. */
#define EM_STATE(a) (*(long *)((char *)(a) + 0x2F0))

#define MOTION(a, b, mode) \
    { \
        int p = EM_RES(self); \
        func_002A8578(self, EM_RES_REC(p, a), EM_RES_REC(p, b), mode, 0.0f, 0, 0); \
    }

__attribute__((section(".text.func_0022CBC8")))
void func_0022CBC8(cEm00 *self)
{
    cVec v;
    float m[4][4];
    CVEC_TEMPS;
    cVec t;
    cEmActor *mate;
    int flag;

    CVEC_ZERO(v);
    flag = 0;
    self->emFlags2 |= 4;
    if (self->emNo == 0x214)
        mate = D_005864F0.unk560[1];
    else
        mate = D_005864F0.unk560[0];
    if (mate != 0) {
        if ((EM_STATE(mate) & 0xFFFF00000000L) == 0x3B0000000000L)
            flag = 1;
        else
            flag = 0;
    }
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    if (self->step == 11 && D_005864F0.unk5A2 != 0)
        self->step = 12;

    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        MOTION(0x10C0, 0x10C8, 10);
        /* cSnd_SeCall_2CBA48 takes a struct cObj * (cSnd.h); cEm00 starts with one. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, (short)(GetSeqSEBase(self) + 10),
                           (struct cObj *)self, 0, 0, 0, 0);
        self->timer = 150.0f;
        self->step++;
    case 1:
        /* The cGameObj and cObjBase calls take their base class; cEm00 begins with it. */
        cGameObj_SetTgtTurn((cGameObj *)self, &self->unk580, self->speedRate * 0.19634955f);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (capVu0MagnitudeSqXZ(&self->unk580.x, &self->pos->x) < 1.0f)
            self->step++;
        self->timer -= self->speedRate;
        if (mate == 0 || self->timer <= 0.0f) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        }
        break;
    case 2:
        {
            int p = EM_RES(self);
            int rec = EM_RES_REC(p, 0x1A98);

            func_002A8578(self, rec, rec, 10, 0.0f, 0, 0);
        }
        if (self->emNo == 0x214)
            Obj293_OrByte_5A3(&D_005864F0, 1);
        else
            Obj293_OrByte_5A3(&D_005864F0, 2);
        self->timer = 90.0f;
        self->step++;
    case 3:
        if (mate != 0)
            cGameObj_SetTgtTurn((cGameObj *)self, mate->pos, self->speedRate * 0.19634955f);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (mate == 0 || self->timer <= 0.0f) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        } else if (D_005864F0.unk5A0 != 0) {
            self->step++;
        }
        break;
    case 4:
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            self->timer = 16.0f;
        else
            self->timer = 45.0f;
        self->step++;
    case 5:
        if (mate != 0)
            cGameObj_SetTgtTurn((cGameObj *)self, mate->pos, self->speedRate * 0.19634955f);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (mate == 0) {
            Obj293_ClearBytes_5A0_5A3(&D_005864F0);
            func_002705D8(self);
        } else {
            self->timer -= self->speedRate;
            if (self->timer <= 0.0f)
                self->step++;
        }
        break;
    case 6:
        MOTION(0x1AA8, 0x1AAC, 3);
        self->unk590.x = 0.0f;
        self->unk590.y = 0.0f;
        self->unk590.z = 0.0f;
        if (mate != 0) {
            MtxInitRotY(&m[0][0], mate->rot[1]);
            v.x = self->scale.x * 0.0902f;
            v.y = 0.0f;
            v.z = self->scale.z * 1.8281f;
            sceVu0ApplyMatrix(&v, m, &v);
            {
                cVec *tp = &tmp_;

                CVEC_COPY(tmp_, mate->pos);
                CVEC_ADD_TO(tmp_, &v);
                CVEC_COPY(ret_, tp);
            }
            CVEC_FROM_RET(v);
            CVEC_SUB(&v, self->pos);
            cVec_copy3(&self->unk590, &ret_);
            self->unk590.y = 0.0f;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        self->step++;
    case 7:
        {
            float k = 0.1f;
            cVec *tp = &t;

            CVEC_COPY(t, &self->unk590);
            CVEC_MUL_SCALAR(t, k);
            CVEC_COPY(tmp_, tp);
        }
        {
            float k = self->speedRate;
            cVec *tp = &t;

            CVEC_COPY(t, &tmp_);
            CVEC_MUL_SCALAR(t, k);
            CVEC_COPY(ret_, tp);
        }
        CVEC_FROM_RET(v);
        CVEC_ADD_TO(*self->pos, &v);
        VU0_VSUB_XYZ_IP(&self->unk590, 0, &v);
        if (moveMotion(self) != 0)
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (D_005864F0.unk5A1 != 0) {
            self->unk617 = 1;
            self->step++;
        } else if (self->seqFlags & GAMEOBJ_MOTION_END) {
            if (self->emNo == 0x214)
                Obj293_OrByte_5A4(&D_005864F0, 1);
            else
                Obj293_OrByte_5A4(&D_005864F0, 2);
        }
        break;
    case 8:
        MOTION(0x1AB8, 0x1ABC, 0);
        if (mate != 0) {
            MtxInitRotY(&m[0][0], mate->rot[1]);
            v.x = self->scale.x * 0.0f;
            v.y = 0.0f;
            v.z = self->scale.z * 0.0f;
            sceVu0ApplyMatrix(&v, m, &v);
            {
                cVec *tp = &tmp_;

                CVEC_COPY(tmp_, mate->pos);
                CVEC_ADD_TO(tmp_, &v);
                CVEC_COPY(ret_, tp);
            }
            CVEC_ASSIGN_ARG(*self->pos, ret_);
            self->rot.y = Adjust_theta(self->rot.y);
        }
        self->step++;
    case 9:
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 30, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        self->unk617 = 1;
        if (flag == 0)
            cEm00_setState(self, 1, 3, 1);
        break;
    case 10:
        MOTION(0x1AC8, 0x1ACC, 0);
        self->timer2 = 1.0f;
        self->timer3 = 30.0f;
        self->step++;
    case 11:
        {
            float acc = self->timer2 + self->speedRate * 0.02f;

            self->timer2 = acc;
            if (2.0f < acc)
                self->timer2 = 2.0f;
        }
        SetMotionStep(self, mate->speedRate * self->timer2);
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->timer3 > 0.0f) {
            self->timer3 -= self->speedRate;
            if (self->timer3 <= 0.0f)
                InitRenderStruct_2A8608((cGameObj *)self, 0x58, 0x28, 0, 0, 0);
        }
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        self->unk617 = 1;
        if (flag == 0)
            cEm00_setState(self, 1, 3, 1);
        break;
    case 12:
        self->rot.y = D_005864F0.unk59C;
        MOTION(0x1AD8, 0x1ADC, 0);
        {
            float *from = &self->pos->x;

            self->timer = Turn_dest(from, self->rot.y, &Getplayer()->pos->x, 0.7853982f);
        }
        MtxInitRotY(&m[0][0], Adjust_theta(self->rot.y + self->timer));
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.5f;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            v.z = 1.0f;
            break;
        case 2:
            v.z = 1.0f;
            break;
        case 3:
            v.z = 1.0f;
            break;
        case 4:
            v.z = 1.0f;
            break;
        case 5:
            v.z = 2.0f;
            break;
        }
        {
            cVec *t_ = &tmp_;

            CVEC_COPY(tmp_, &v);
            sceVu0ApplyMatrix(t_, m, t_);
            CVEC_COPY(ret_, t_);
        }
        cVec_copy3(&self->unk590, &ret_);
        self->step++;
    case 13:
        if (self->seqFlags & 0x10) {
            float k = self->speedRate;
            float d = self->timer * 0.3f * k;
            cVec *tp = &tmp_;

            self->rot.y += d;
            self->timer -= d;
            CVEC_COPY(tmp_, &self->unk590);
            CVEC_MUL_SCALAR(tmp_, k);
            CVEC_COPY(ret_, tp);
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        if (moveMotion(self) != 0)
            self->step++;
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
            if (self->unk1864 != 0)
                self->step = 16;
        } else {
            self->unk1864 = 0;
        }
        break;
    case 14:
        self->unk1864 = 0;
        MOTION(0x1AE0, 0x1AE4, 0);
        self->timer2 = 25.0f;
        self->step++;
    case 15:
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        {
            float k = self->speedRate;
            float d = self->timer * 0.3f * k;
            cVec *tp = &tmp_;

            self->rot.y += d;
            self->timer -= d;
            CVEC_COPY(tmp_, &self->unk590);
            CVEC_MUL_SCALAR(tmp_, k);
            CVEC_COPY(ret_, tp);
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        self->timer2 -= self->speedRate;
        if (self->timer2 <= 0.0f)
            self->step = 16;
        if (self->unk1864 != 0)
            self->step = 16;
        if (self->seqFlags & GAMEOBJ_MOTION_END) {
            StoreMotionParamsBoth_2609A8(self, 40, 0, 0x3E, -1, 0);
            func_00260B30(self);
        }
        if (func_00275888((cGameObj *)self, 2.5f) != 0)
            self->step = 16;
        break;
    case 16:
        MOTION(0x1AE8, 0x1AEC, 3);
        self->step++;
    case 17:
        if (moveMotion(self) != 0)
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    }
    if (self->seqFlags & 0x20)
        cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
}

#else
INCLUDE_ASM("asm/nonmatching", func_0022CBC8);
#endif
