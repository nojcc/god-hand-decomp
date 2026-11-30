/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cEmManage.h"
#include "godhand/cVec.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/motion.h"
#include "godhand/sceVu0.h"


static __inline__ int motionBlock_at(char *block, int ofs)
{
    return *(int *)(block + ofs) + (int)block;
}

struct ThrowerObj;

extern char D_005CAE50[];
extern void func_001268F0(int *p);
extern void cOm_attachThrown(struct ThrowerObj *self);
extern void cCollisionScroll_SetCollEnableByName(void *a0, long a1, int a2);
extern void func_00124EC0(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);

/* The player's catch: step 0 aims unk580 straight ahead, looks for an enemy
 * within 40 and pi of the facing, and if one is found aims at it; the catch
 * motion and its partner's motion are the back pair when the enemy is more
 * than 3/4 pi off the facing, the front pair otherwise. Step 1 turns toward
 * unk580 while the motion allows it, and ends the state with the motion. */
__attribute__((section(".text.func_00115310")))
void func_00115310(pl00 *self)
{
    cVec pos;
    cGameObj *target;
    cVec *from;
    cVec *at;
    float turn;
    float off;
    int back;

    self->base.hitFlash = 5.0f;
    cEmManage_SetSlotWait(&D_005864F0, 2);
    cEmManage_SetPlCatched(&D_005864F0);
    self->unk5DC = 1.25f;
    self->base.speedRate = 1.25f;
    SetMotionStep(self, 1.25f);
    switch (self->base.step) {
    case 0:
        self->comboSlot = 0;
        self->comboSet = 0;
        back = 0;
        func_001268F0((int *)self);
        Obj0000_Clear_Fields_640_648_124E58(self);
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        self->base.unk580.z = 1.0f;
        sceVu0ApplyMatrix(&self->base.unk580, self->base.mtx, &self->base.unk580);
        CVEC_COPY(pos, self->base.pos);
        target = func_00291010(&D_005864F0, &pos, self->base.rot.y, 40.0f, 3.1415927f, 0, 0, 0);
        self->held = target;
        if (target != 0) {
            at = cGameObj_vt(target)->getPos((char *)target + cGameObj_vt(target)->getPosDelta);
            CVEC_PUT(&self->base.unk580, *at);
            from = self->base.pos;
            at = cGameObj_vt(self->held)->getPos((char *)self->held + cGameObj_vt(self->held)->getPosDelta);
            off = Turn_dest((float *)from, self->base.rot.y, (float *)at, 3.1415927f);
            off = absf(off);
            if (off > 2.3561945f)
                back = 1;
        }
        self->stepScale = self->base.rot.y;
        if (back != 0) {
            cOm_attachThrown((struct ThrowerObj *)self);
            if (self->sub6A0 != 0) {
                func_002A8578(self->sub6A0, motionBlock_at(self->base.pack, 0x378),
                              motionBlock_at(self->base.pack, 0x394), 0, 0.0f, 0, 0);
                cCollisionScroll_SetCollEnableByName(D_005CAE50, ((cOmBase *)self->sub6A0)->modelHandle, 0);
            }
            func_002A8578(self, motionBlock_at(self->base.pack, 0x35C),
                          motionBlock_at(self->base.pack, 0x360), 0, 0.0f, 0, 0);
            self->stepScale = self->base.rot.y + 3.1415927f;
            self->stepScale = Adjust_theta(self->stepScale);
        } else {
            cOm_attachThrown((struct ThrowerObj *)self);
            if (self->sub6A0 != 0) {
                func_002A8578(self->sub6A0, motionBlock_at(self->base.pack, 0x6E8),
                              motionBlock_at(self->base.pack, 0x6EC), 0, 0.0f, 0, 0);
                cCollisionScroll_SetCollEnableByName(D_005CAE50, ((cOmBase *)self->sub6A0)->modelHandle, 0);
            }
            func_002A8578(self, motionBlock_at(self->base.pack, 0x6E0),
                          motionBlock_at(self->base.pack, 0x6E4), 0, 0.0f, 0, 0);
        }
        Obj0000_Clear_Fields_640_648_124E58(self);
        self->base.step++;
    case 1:
        func_00124EC0(self);
        if (self->base.seqFlags & 0x10) {
            turn = Turn_dest((float *)self->base.pos, self->stepScale, (float *)&self->base.unk580, 0.22439948f);
            self->stepScale = self->stepScale + turn;
            self->stepScale = Adjust_theta(self->stepScale);
            self->base.rot.y = self->base.rot.y + turn;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        }
        if (moveMotion(self) != 0) {
            pl00_clearMotionCam(self, 1, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;
    }
}
