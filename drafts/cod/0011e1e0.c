/* NON_MATCHING func_0011E1E0 (sn-2.95.3-136): three words over retail: the second add copies
 * &ofs and &tmp_ into new registers where retail reuses the ones the first add set up, and retail
 * also saves $f20. */
#include "include_asm.h"
#include "godhand/cEm00.h"
#include "godhand/mtx.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"

#define ROOM_CATCH_A    0x303   /* the catch happens at a fixed point */
#define ROOM_CATCH_B    0x4F    /* the catch happens at the origin */
#define ROOM_CATCH_C    0x804   /* the catch happens just above the origin */

extern void CallWithAndClearField698_12AC28(char *a0);
extern void func_0012B928(char *a0);
extern void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
extern void func_00124EC0(void *obj);
extern void cSnd_DieDemoStart(cSnd *self);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern short func_0012C0F8(void *a0, int a1);
extern void func_0012C348(int a0, unsigned int a1);

#ifdef NON_MATCHING
/* The player caught by the enemy em (unk694), two hits: step 0 puts the player 2.8 behind the
 * catch point (the player's position, or a fixed point in three rooms) and em just in front of
 * the player facing it, and starts the first hold; step 2 the second. The first motion-end bit of
 * each hold hits the player once, for 5 and then 25 times em's catch damage scale (0 without em);
 * the second hit kills the player when it empties the hit points (death sound and demo) and plays
 * the plain hit sound otherwise. */
__attribute__((section(".text.func_0011E1E0")))
void func_0011E1E0(pl00 *self)
{
    float mtx[16];
    cVec pos;
    cVec ofs;
    CVEC_TEMPS;
    struct cEm00 *em;

    em = self->unk694;
    CVEC_ZERO(pos);
    CVEC_ZERO(ofs);
    self->base.objFlags |= 0x10000;
    self->base.hitFlash = 5.0f;
    self->unk15F4 |= 0x2000;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (self->base.step) {
    case 0:
        CallWithAndClearField698_12AC28((char *)self);
        func_0012B928((char *)self);
        switch (D_007474A0.room) {
        default:
            CVEC_ASSIGN(pos, self->base.pos);
            break;
        case ROOM_CATCH_A:
            pos.x = 87.0f;
            pos.y = 3.0f;
            pos.z = -39.0f;
            break;
        case ROOM_CATCH_C:
            pos.x = 0.0f;
            pos.y = 1.01f;
            pos.z = 0.0f;
            break;
        case ROOM_CATCH_B:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        }
        ofs.z = -2.8f;
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        MtxInitRotY(mtx, self->base.rot.y);
        cVec_applyMatrix(&ofs, mtx);
        CVEC_ADD(&pos, &ofs);
        CVEC_PUT(self->base.pos, ret_);
        ofs.x = -0.1445f;
        ofs.z = 0.9874f;
        ofs.y = 0.0f;
        cVec_applyMatrix(&ofs, mtx);
        CVEC_ADD(self->base.pos, &ofs);
        CVEC_PUT(em->pos, ret_);
        em->rot.y = self->base.rot.y + 3.1415927f;
        em->rot.y = Adjust_theta(em->rot.y);
        cEm00_GetPlMotion(em, 0x17, 0.0f, 0.0f);
        self->unk15B0 = 1;
        self->base.unk56E = 60;
        self->base.step++;
        self->stepCount = 0;
    case 1:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            pl00_clearMotionCam(self, 1, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if ((self->base.seqFlags & 1) && self->stepCount == 0) {
            self->stepCount = 1;
            cCoreSave_addGameLevelPoint(&D_00569B70, -160);
            if (em != 0) {
                func_0012C0F8(self, (int)(em->unk76C * 5.0f));
            }
            func_0012C348((int)self, 2);
        }
        break;
    case 2:
        cEm00_GetPlMotion(em, 0x18, 0.0f, 0.0f);
        self->unk15B0 = 1;
        self->stepCount = 0;
        self->base.unk56E = 60;
        cCoreSave_addGameLevelPoint(&D_00569B70, 100);
        self->base.step++;
    case 3:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            if (self->base.hp > 0) {
                pl00_clearMotionCam(self, 0, 0);
                self->base.mode = 1;
                self->base.phase = 4;
                self->base.step = 0;
                self->base.stepArg = 0;
            } else {
                D_00747A24 |= 8;
            }
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if ((self->base.seqFlags & 1) && self->stepCount == 0) {
            self->stepCount = 1;
            cCoreSave_addGameLevelPoint(&D_00569B70, -320);
            if (em != 0) {
                func_0012C0F8(self, (int)(em->unk76C * 25.0f));
            }
            func_0012C348((int)self, 2);
            if (self->base.hp <= 0) {
                self->base.hp = 0;
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD6, self, 0, 0, 0, 0);
                cSnd_DieDemoStart(&D_005FEE00);
                cCoreSave_addGameLevelPoint(&D_00569B70, -1000);
                self->base.motionFlags |= 8;
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, self, 0, 0, 0, 0);
            }
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0011E1E0);
#endif
