/* NON_MATCHING func_0011F810 (sn-2.95.3-136): two words over retail: retail forms &best in a
 * saved register where it is zeroed and keeps it for the nearest-point search, which moves every
 * saved register after it; the prologue stores are scheduled differently. */
#include "include_asm.h"
#include "godhand/cEm00.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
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
#include "../cvec_pending.h"

#define ROOM_CATCH_NEAREST  0x605   /* the player is moved to the nearer of two points */

extern void CallWithAndClearField698_12AC28(char *a0);
extern void func_0012B928(char *a0);
extern void func_001299F0(cGameObj *self, cGameObj *held, cVec *offset, int how, float turn);
extern void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
extern void func_00124EC0(void *obj);
extern void cSnd_DieDemoStart(cSnd *self);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern short func_0012C0F8(void *a0, int a1);
extern void func_0012C348(int a0, unsigned int a1);

#ifdef NON_MATCHING
/* The player caught by the enemy em (unk694), one hit: in room 0x605 step 0 moves em to the
 * nearer of two points and puts the player in front of it, facing it; elsewhere func_001299F0
 * places the two. em is lifted 3.78 above the player, and for 15 frames the player moves with
 * em's velocity. The first motion-end bit hits the player for 100 times em's catch damage scale
 * (0 without em), killing it (death sound and demo) when the hit points run out. */
__attribute__((section(".text.func_0011F810")))
void func_0011F810(pl00 *self)
{
    cVec pts[2];
    cVec best;
    float mtx[16];
    cVec ofs;
    cVec at;
    CVEC_TEMPS;
    struct cEm00 *em;
    float dist;
    float minDist;
    unsigned int i;

    CVEC_INIT_XYZ(pts[0], -0.5f, 0.0f, -11.0f);
    CVEC_INIT_XYZ(pts[1], -1.8f, 0.0f, -32.0f);
    em = self->unk694;
    CVEC_ZERO(best);
    CVEC_ZERO(ofs);
    self->base.objFlags |= 0x10000;
    self->base.hitFlash = 5.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    self->unk15F4 |= 0x2000;
    switch (self->base.step) {
    case 0:
        CallWithAndClearField698_12AC28((char *)self);
        func_0012B928((char *)self);
        if (D_007474A0.room == ROOM_CATCH_NEAREST) {
            CVEC_ASSIGN(best, &pts[0]);
            minDist = 1.0e16f;
            for (i = 0; i < 2; i++) {
                dist = capVu0MagnitudeSqXZ(em->pos, &pts[i]);
                if (minDist < dist) {
                    continue;
                }
                minDist = dist;
                CVEC_ASSIGN(best, &pts[i]);
            }
            CVEC_PUT(em->pos, best);
            MtxInitRotY(mtx, em->rot.y);
            ofs.x = -0.2067f;
            ofs.z = 4.6215f;
            ofs.y = 0.0f;
            /* into ret_: the product stays in the return slot for the add */
            CVEC_SET_APPLY(ret_, mtx, &ofs);
            CVEC_INIT_ADD(at, &ret_, em->pos);
            CVEC_PUT(self->base.pos, at);
            self->base.rot.y = em->rot.y + 3.1415927f;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        } else {
            CVEC_INIT_XYZ(at, -0.2067f, 0.0f, 4.6215f);
            /* cGameObj *: cEm00 begins with cGameObj's fields */
            func_001299F0(&self->base, (cGameObj *)em, &at, 0, 3.1415927f);
        }
        if (em != 0) {
            em->pos->y = self->base.pos->y + 3.7757f;
        }
        cEm00_GetPlMotion(em, 0x20, 0.0f, 0.0f);
        self->unk15B0 = 1;
        self->base.unk56E = 15;
        self->base.step++;
    case 1:
        if (self->base.unk56E != 0 && em != 0) {
            self->base.unk56E--;
            CVEC_ADD_TO(*self->base.pos, &em->vel);
        }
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
        if ((self->base.seqFlags & 1) && self->unk15B0 != 0) {
            self->unk15B0 = 0;
            cCoreSave_addGameLevelPoint(&D_00569B70, -320);
            if (em != 0) {
                func_0012C0F8(self, (int)(em->unk76C * 100.0f));
            }
            if (self->base.hp <= 0) {
                self->base.hp = 0;
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD6, self, 0, 0, 0, 0);
                cSnd_DieDemoStart(&D_005FEE00);
                cCoreSave_addGameLevelPoint(&D_00569B70, -1000);
                self->base.motionFlags |= 8;
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, self, 0, 0, 0, 0);
            }
            func_0012C348((int)self, 2);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0011F810);
#endif
