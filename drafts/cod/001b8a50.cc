/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING
 * func_001B8A50: 335 for 334 instructions. In phase 2's knockback scale this build reads
 * the temporary through a copy of its address (daddu v1, s0) where retail addresses
 * sp + 0x40 (0x1B8CA0, 0x1B8CB0), and it loads all three floats of the result before
 * storing them where retail alternates loads and stores (0x1B8CC0..0x1B8CD4). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
/* cEmManage.h and cCollisionSolid.h come before cSnd.h: cSnd.h:21 gives struct cVec 16-byte
 * alignment in C++, and their size checks (cEmManage.h:142, cCollisionSolid.h:126-127) fail
 * after it. */
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmBase.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

/* File-local view. The vtable D_00428C20 is set in 001b87a8.c:38 and 001ae8b0.c:92
 * (func_001B87F0), which passes 0x624 to ClearAndResetFields_1FE278 and 0x620 to
 * cDamageManage_ReleaseDamageGive (001ae8b0.c:93-102). */
typedef struct LobObj {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    cVec home;                          /* 0x600 set from pos in phase 0, restored on landing */
    cVec vel;                           /* 0x610 */
    cDamageUnit *give;                  /* 0x620 */
    cDamageUnit *take;                  /* 0x624 */
    short timer;                        /* 0x628 */
    char unk62A[2];
    int se;                             /* 0x62C handle from cSnd_SeCall_2CBA48 (0x1B8B68) */
    unsigned char launched;             /* 0x630 */
} LobObj;

/* None of these has a header prototype yet. KillEffect's definition takes int a0
 * (00306200.c:20); retail passes the object (0x1B8E1C). VecRotY's definition is
 * (int a0, int angle) (0013da98.c:17); retail passes dst, src and the angle in f12
 * (0x1B8B94..0x1B8BA0). */
extern void KillEffect(void *owner, int a1, int a2);
extern void cSnd_SeStop(cSnd *self, int handle);
extern int cSnd_SeCall(cSnd *self, int slot, short key, cVec *pos, int a4, int a5);
extern void VecRotY(cVec *dst, cVec *src, float angle);
extern float func_002DA7A8(float *a0, float *a1, float a2);
extern void cOmBase_calcParabolaVector(cOmBase *self, cVec *out, cVec *start, cVec *end,
                                       float height, float gravity);
extern int cOmBase_checkDamage(cOmBase *self, cDamageTake *take);

/* The object's lock-on point: vtable entry 0x84 called on self + entry 0x80's delta
 * (cGameObj.h:65-67). */
static __inline__ cVec *LobObj_lockOn(LobObj *self)
{
    return cGameObj_vt((cGameObj *)self)->lockOn((char *)self +
                                                  cGameObj_vt((cGameObj *)self)->lockOnDelta);
}

/* *out = *in * s: operator* by a scalar, through a temporary (001bc748.cc:37). */
static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

/* Stepped by phase (0x1B8A78..0x1B8AB0):
 * - 0: SetEffect id 0x13 on itself, home = pos, timer 90 when launched is 0 (and launched
 *   set) or 180 (0x1B8AC0..0x1B8B10); phase 1, then on into it.
 * - 1: counts the timer down (0x1B8C64); at 0 it waits while bit 0 of flags2 is clear
 *   (0x1B8B3C). Otherwise it starts sound 0x1A, takes a target (0, 0, 4) turned by the
 *   player's rot.y plus the player's pos plus fRand1_1 * 8 in x and z (rand.h:8), adds
 *   func_002DA7A8(pos, target, rot.y) to rot.y and sets vel with
 *   cOmBase_calcParabolaVector (0x1B8B68..0x1B8C2C), turns its take on if it has one
 *   (0x1B8C38), timer 15, phase 2.
 * - 2: when hit (cOmBase_checkDamage == 1, 0x1B8C80) vel = knock * 0.08,
 *   vel.y + 0.099999994, and the take goes off (0x1B8C88..0x1B8CFC). It moves by
 *   vel * speed rate and falls by 0.01 * rate (0x1B8D00..0x1B8D5C). Once the timer is
 *   out (0x1B8D60) it lands when ChkLine finds the ground or it is 10 below the player
 *   (0x1B8DA0..0x1B8DFC): sound off, KillEffect, the give on at the hit point if it has
 *   one, two sounds, SetEffectPos 0x14, the take off, pos = home, timer 2, phase 3
 *   (0x1B8E00..0x1B8F1C). Not landed: nothing more (0x1B8E00); timer left: it counts
 *   down (0x1B8F24).
 * - 3: when the timer is out, phase 0 and the give off if it has one (0x1B8F30..0x1B8F54);
 *   the timer counts down each call.
 * Other phases do nothing (0x1B8A98, 0x1B8AB0).
 * The (cObj *)self casts: cOmBase begins with the cObj fields (cOmBase.h:37,
 * cGameObj.h:100, cObjBase.h:102, cObj.h:33). The take is a cDamageTake to
 * cOmBase_checkDamage (checkDamage__7cOmBaseP11cDamageTake, cDamageUnit.h:238). */
__attribute__((section(".text.func_001B8A50")))
void func_001B8A50(LobObj *self)
{
    /* two is kept: with it the end of phase 2 is scheduled as retail's (beql with 3 in its
     * delay slot at 0x1B8EE8, 2 after the label at 0x1B8F0C). "335 for 334 instructions";
     * "176 words differ (of 334)" with 2 written at both uses, and that tail differs. */
    int two;

    switch (self->base.phase) {
    case 0:
        SetEffect(0, 0x13, (cObj *)self, 0, 0, (cObj *)-1);
        CVEC_ASSIGN(self->home, self->base.pos);
        if (self->launched == 0) {
            self->timer = 90;
            self->launched = 1;
        } else {
            self->timer = 180;
        }
        self->base.step = 0;
        self->base.phase = 1;
        self->base.stepArg = 0;
    case 1:
        if (self->timer <= 0) {
            /* Read unsigned: retail loads flags2 with lwu (0x1B8B34), as 001bc748.cc:29-31;
             * without the cast this build has lw there, the only word that changes. */
            long f2 = (unsigned int)self->base.flags2;

            if ((f2 & 1) == 0) {
                break;
            }
            self->se = cSnd_SeCall_2CBA48(sndSys(), 2, 0x1A, (cObj *)self, 0, 0, 0, 0);
            {
                cVec target;

                CVEC_INIT_XYZ(target, 0.0f, 0.0f, 4.0f);
                VecRotY(&target, &target, Getplayer()->rot.y);
                CVEC_ADD_TO(target, Getplayer()->pos);
                target.x += fRand1_1() * 8.0f;
                target.z += fRand1_1() * 8.0f;
                self->base.rot.y += func_002DA7A8(&self->base.pos->x, &target.x, self->base.rot.y);
                cOmBase_calcParabolaVector(&self->base, &self->vel, self->base.pos, &target, 1.0f,
                                           -0.01f);
            }
            if (self->take != 0) {
                cDamageUnit_SetDamageCollActive(self->take, 1);
            }
            self->timer = 15;
            self->base.phase = 2;
            self->base.stepArg = 0;
            self->base.step = 0;
        } else {
            self->timer--;
        }
        break;
    case 2: {
        float rate;

        if (cOmBase_checkDamage(&self->base, (cDamageTake *)self->take) == 1) {
            {
                cVec ret;

                vec_scale_to(&ret, &self->base.knock, 0.08f);
                CVEC_ASSIGN_VEC(self->vel, ret);
            }
            self->vel.y += 0.099999994f;
            cDamageUnit_SetDamageCollActive(self->take, 0);
        }
        rate = cEmManage_GetSpeedRate(&D_005864F0);
        {
            cVec ret;

            vec_scale_to(&ret, &self->vel, rate);
            CVEC_ADD_TO(*self->base.pos, &ret);
        }
        self->vel.y += rate * -0.01f;
        if (self->timer <= 0) {
            cVec hit;
            int landed;

            CVEC_ZERO(hit);
            landed = 1;
            if (ChkLine(&self->base.posA, self->base.pos, &hit, 0, 7, 0, 0, 0, 0, 0, 0, 0,
                        landed) == 0) {
                landed = 0;
            }
            if (Getplayer()->pos->y - 10.0f > self->base.pos->y) {
                CVEC_ASSIGN(hit, self->base.pos);
                landed = 1;
            }
            if (landed == 1) {
                two = 2;
                cSnd_SeStop(sndSys(), self->se);
                KillEffect(self, 0, two);
                if (self->give != 0) {
                    cDamageUnit_SetDamageCollOffset(self->give, &hit);
                    cDamageUnit_SetDamageCollActive(self->give, 1);
                }
                cSnd_SeCall(sndSys(), 0, 0x5B, LobObj_lockOn(self), 0, 0);
                cSnd_SeCall(sndSys(), 2, 0x17, LobObj_lockOn(self), 0, 0);
                SetEffectPos(0, 0x14, 0, &hit, 1.0f, -1);
                if (self->take != 0) {
                    cDamageUnit_SetDamageCollActive(self->take, 0);
                }
                CVEC_PUT(self->base.pos, self->home);
                self->timer = two;
                self->base.phase = 3;
                self->base.step = 0;
                self->base.stepArg = 0;
            }
        } else {
            self->timer--;
        }
        break;
    }
    case 3:
        if (self->timer <= 0) {
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->give != 0) {
                cDamageUnit_SetDamageCollActive(self->give, 0);
            }
        }
        self->timer--;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001B8A50);
#endif

}
