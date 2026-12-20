/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules mtc1. NON_MATCHING
 * C++ for the slot order: the no-enemy branch's offsets (sp + 0x0, 0x11D744) share the
 * matrix's slot (MtxInitRotY at 0x11D5E0, 0x11D764), and the second enemy's sum and temporary
 * (0x50, 0x60, 0x11D7C8) reuse the first block's add and sum slots.
 * func_0011D4B0: 31 words differ (of 351). Retail keeps &off in s5 and &rot in s6 (0x11D5EC,
 * 0x11D614) where this build swaps them, stores off.x and off.y before MtxInitRotY's
 * argument (0x11D5D4), and for the second enemy sets a2 before a1 (0x11D788, 0x11D78C) and
 * takes &v and &t before loading the player's position (0x11D7A0, 0x11D7A4), where this
 * build sets a1 first and takes them after. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void CallWithAndClearField698_12AC28(pl00 *self);
extern void func_0012B928(pl00 *self);
extern void func_001299F0(pl00 *self, cEm00 *em, float *ofs, int a3, float angle);
extern void cEm00_GetPlMotion(cEm00 *self, int motion, float a2, float a3);
extern void func_00124EC0(pl00 *self);
extern void pl00_clearMotionCam(pl00 *self, int a1, int a2);
extern void func_0012C0F8(pl00 *self, int damage);
extern void cSnd_DieDemoStart(cSnd *self);
extern void func_0012C348(pl00 *self, int a1);
extern unsigned short D_00747A50;

/* A helper, not ofs[1] at the call: retail loads -0.0731 and 1.0 into f0 and f1 (0x11D72C,
 * 0x11D738) only this way; "35 words differ (of 351)" with ofs[1] or a float local. */
static __inline__ float ofs_y(float *v)
{
    return v[1];
}

/* The player's step while an enemy holds it (unk694, pl00.h:57), with D_005864F0's first slot
 * (0x560) as a second enemy, dropped when its hp is 0 or less (movz at 0x11D4F8). Every frame it
 * sets objFlags 0x10000, unk15F4 0x2000 and hitFlash 5.0, calls cCollisionSolidManage_SetActive
 * with 0 for the player (0x11D530) and cEmManage_SetPlCatched (0x11D538). By step (0x11D544):
 * step 0 (0x11D55C) runs, then falls into step 1 (0x11D878); any other step returns (0x11D554).
 * Step 0: with a holding enemy (beql at 0x11D56C), sets the player's position to (0, 0, 4) turned
 *   by its rot.y, plus (5.5, 0, -94.5) when D_00747A50 is 0x103 (0x11D588) and plus nothing
 *   otherwise (0x11D640), then the enemy's to (-0.605, 0, -0.0731) turned the same way plus the
 *   player's position (0x11D6C8), with rot.y the player's plus pi through Adjust_theta (0x11D700).
 *   Without one it calls func_001299F0 with those offsets (0x11D74C). With a second enemy (beqz at
 *   0x11D754) it places that one at (-2.1514, 0, -4.1014) turned by the player's rot.y from the
 *   player (0x11D7D4), with rot.y the player's plus pi/2, in mode 0 phase 0x52 step 2, calls
 *   cEm00_GetPlMotion on the holding enemy with 0x11 (0x11D82C) and sets stepArg 1; without one,
 *   with 0x12 and stepArg 0 (0x11D840). Then it adds -0x140 level points, sets unk15B0 and steps
 *   on.
 * Step 1: when moveMotion returns nonzero (0x11D888) with hp left (blez at 0x11D894) the player
 *   goes to mode 1 phase 4; with none it ORs 8 into D_00747A24 (0x11D8C4). With seqFlags bit 0
 *   (0x11D8FC) with unk15B0 set (0x11D908) it clears unk15B0, passes func_0012C0F8
 *   the holding enemy's unk76C (cEm00.h:289) times 40 with stepArg set or 25 without (0x11D91C)
 *   when there is a holding enemy (0x11D910), then with no hp left (bgtz at 0x11D970) starts the
 *   death demo with SE 0xD6 and -1000 level points, else plays SE 0xD7 (0x11D9D0), and calls
 *   func_0012C348 (0x11D9F8). */
__attribute__((section(".text.func_0011D4B0")))
void func_0011D4B0(pl00 *s1)
{
    /* unk560 is typed cEmActor (cEmManage.h:125), which has no fields at 0x2F4..0x2F7; this
     * function writes them (0x11D814..0x11D830), and cEm00 starts with CGAMEOBJ_FIELDS
     * (cEm00.h:221). */
    cEm00 *em2 = (cEm00 *)D_005864F0.unk560[0];
    cEm00 *s0 = s1->unk694;

    if (em2 != 0 && em2->hp <= 0)
        em2 = 0;
    s1->base.objFlags |= 0x10000;
    s1->unk15F4 |= 0x2000;
    s1->base.hitFlash = 5.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &s1->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (s1->base.step) {
    case 0:
        CallWithAndClearField698_12AC28(s1);
        func_0012B928(s1);
        if (s0 != 0) {
            float mtx[16];
            cVec off;
            cVec add;
            cVec sum;
            cVec rot;
            cVec t;

            CVEC_ZERO(off);
            CVEC_ZERO(add);
            if (D_00747A50 == 0x103) {
                add.x = 5.5f;
                add.y = 0.0f;
                add.z = -94.5f;
                /* off.z is stored in each arm as retail does (0x11D5B0, 0x11D5C8): "347 for
                 * 351 instructions" with it stored once after the arms. */
                off.z = 4.0f;
            } else {
                add.x = 0.0f;
                add.y = 0.0f;
                add.z = 0.0f;
                off.z = 4.0f;
            }
            off.x = 0.0f;
            off.y = 0.0f;
            MtxInitRotY(mtx, s1->base.rot.y);
            CVEC_COPY(t, &off);
            sceVu0ApplyMatrix(&t, mtx, &t);
            CVEC_COPY(rot, &t);
            CVEC_COPY(t, &rot);
            VU0_VADD_XYZ_IP(&t, 0, &add);
            CVEC_COPY(sum, &t);
            CVEC_PUT(s1->base.pos, sum);
            off.x = -0.605f;
            off.y = 0.0f;
            off.z = -0.0731f;
            CVEC_COPY(t, &off);
            sceVu0ApplyMatrix(&t, mtx, &t);
            CVEC_COPY(rot, &t);
            CVEC_COPY(t, &rot);
            VU0_VADD_XYZ_IP(&t, 0, s1->base.pos);
            CVEC_COPY(sum, &t);
            CVEC_PUT(s0->pos, sum);
            s0->rot.y = s1->base.rot.y + 3.1415927f;
            s0->rot.y = Adjust_theta(s0->rot.y);
        } else {
            float ofs[4];

            ofs[1] = 0.0f;
            ofs[0] = -0.605f;
            ofs[2] = -0.0731f;
            ofs[3] = 1.0f;
            func_001299F0(s1, s0, ofs, 0, ofs_y(ofs));
        }
        if (em2 != 0) {
            float mtx[16];
            cVec v;
            cVec sum;
            cVec t;

            CVEC_ZERO(v);
            MtxInitRotY(mtx, s1->base.rot.y);
            v.x = -2.1514f;
            v.y = 0.0f;
            v.z = -4.1014f;
            cVec_applyMatrix(&v, mtx);
            CVEC_COPY(t, s1->base.pos);
            VU0_VADD_XYZ_IP(&t, 0, &v);
            CVEC_COPY(sum, &t);
            CVEC_PUT(em2->pos, sum);
            em2->rot.y = s1->base.rot.y + 1.5707964f;
            em2->stepArg = 0;
            em2->mode = 0;
            em2->step = 2;
            em2->phase = 0x52;
            cEm00_GetPlMotion(s0, 0x11, 0.0f, 0.0f);
            s1->base.stepArg = 1;
        } else {
            cEm00_GetPlMotion(s0, 0x12, 0.0f, 0.0f);
            s1->base.stepArg = 0;
        }
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        s1->unk15B0 = 1;
        s1->base.step++;
        /* fallthrough */
    case 1:
        func_00124EC0(s1);
        if (moveMotion(s1) != 0) {
            if (s1->base.hp > 0) {
                pl00_clearMotionCam(s1, 0, 0);
                s1->base.mode = 1;
                s1->base.phase = 4;
                s1->base.step = 0;
                s1->base.stepArg = 0;
            } else {
                D_00747A24 |= 8;
            }
        }
        /* cGameObj begins with cObjBase's fields (CGAMEOBJ_FIELDS, cGameObj.h:131), and these
         * take a cObjBase (cObjBaseFn.h:18-20), as at 002508d8.cc:346. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s1, 1.0f);
        if ((s1->base.seqFlags & 1) != 0 && s1->unk15B0 != 0) {
            s1->unk15B0 = 0;
            if (s0 != 0) {
                if (s1->base.stepArg != 0)
                    func_0012C0F8(s1, (int)(s0->unk76C * 40.0f));
                else
                    func_0012C0F8(s1, (int)(s0->unk76C * 25.0f));
            }
            /* cSnd_SeCall_2CBA48 takes a cObj (cSnd.h:212); the player is passed as one. */
            if (s1->base.hp <= 0) {
                cSnd *g = &D_005FEE00;

                s1->base.hp = 0;
                cSnd_SeCall_2CBA48(g, 0, 0xD6, (cObj *)s1, 0, 0, 0, 0);
                cSnd_DieDemoStart(g);
                cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
                s1->base.motionFlags |= 8;
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, (cObj *)s1, 0, 0, 0, 0);
            }
            func_0012C348(s1, 2);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0011D4B0);
#endif

}
