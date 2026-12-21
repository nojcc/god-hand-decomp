/* sn-2.95.3-136, fp_hazard_rules fdiv,mtc1, extern_jtbl D_00432D60 D_00432F50 D_00433130
 * D_00433150. NON_MATCHING func_0020F3C0: 513 for 509 instructions. Retail's slide branch
 * jumps into the store and call of func_002A74E0 at 0x20FA38 where this build makes its own,
 * and several vectors of the ChkLine block sit in other saved registers than retail's
 * (0x20F84C..0x20F8DC). */
#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cModel.h"
#include "godhand/emPhaseTable.h"
#include "godhand/cVec.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern int D_007476B0;
/* The enemy phase handlers, 0xAE entries (the clamp at 0x20FA68). */
extern EmPhaseTable D_003BF1C8;
/* No header declares these; the types are the definitions' (002894b8.c:69, 001632e8.c:75,
 * 00276478.c:26, 00178980.c:19). */
extern int cEmManage_countEmNearerPlayer(cEmManage *self, cEmActor *skip);
extern int cEm00_stepFadeIn(cEm00 *self);
extern void func_00276478(cEm00 *self);
extern void func_0028ED78(int a0);

/* The float at 0x175C, inside cEm00's unk1758[0x8] (cEm00.h:388); (float *): the field has no
 * name or type yet. */
#define UNK175C(s) (*(float *)&(s)->unk1758[4])

/* The enemy's frame. unk16D8 becomes the count of enemies nearer the player (0x20F3F4), then
 * by enemy number: 3 more in the dark world for the default case (0x20F42C); 6 for 0x205,
 * 0x207, 0x208, 0x224 and 0x241 when it is 2..5 (0x20F44C); 6 more for 0x20F when below 6
 * (0x20F468); 6 for 0x211 (0x20F480); 0 for the fourteen numbers at 0x20F48C.
 * At game levels 1 and 2 (0x20F4C0, 0x20F4F0) unk16D8 is zeroed while unk1760 runs; when it
 * equals the level, 0x175C counts up by speedRate and past 150 is zeroed with unk1760 set to
 * 90 (0x20F51C); otherwise, and at other levels, 0x175C is zeroed.
 * With emFlags 0x8000 (0x20F54C) it clears emFlags 0x200000 and copies unk16B0 while slideTime
 * runs, else the player's position, into unk16A0 (0x20F598). Otherwise it goes on every eighth
 * frame by unk17D0, every frame for the 25 numbers at 0x20F60C, or once when emFlags2 bit 0
 * is set, which it clears (0x20F610). It calls func_0026F328 (0x20F638) and aims at unk16B0
 * while slideTime runs (0x20F640); else at the player when within 3 on the ground and 1.5 in
 * height (0x20F6DC), or at a point the game level and unk17D0 pick (0x20F710..0x20F818) turned
 * by the player's matrix (0x20F82C), pulled 0.3 back toward the player when a line to it from
 * the player hits (0x20F8E0..0x20FA1C). Either way it clears CEM00_FLAG2_STORED_WAIT, calls
 * func_002A74E0 (0x20FA3C) and sets the bit when func_002A7CA0 returns nonzero (0x20FA48).
 * Then it zeroes a phase of 0xAE and up and runs the phase's handler (0x20FA64..0x20FAF0).
 * With emFlags 0x08008000 it calls func_002A87E8 when playerDist is under 400 (0x20FB30); else
 * unless cEm00_stepFadeIn returns nonzero (0x20FB40), func_00276478 for enemy 0x26A (0x20FB60)
 * or func_002A87E8 (0x20FB70). It clears unk1866 and hitCount and calls func_0028ED78
 * (0x20FB80). */
__attribute__((section(".text.func_0020F3C0")))
void func_0020F3C0(cEm00 *self)
{
    int go;
    unsigned int level;

    /* (cEmActor *): the manager's entries start with the enemy (002894b8.c:69). */
    self->unk16D8 = cEmManage_countEmNearerPlayer(&D_005864F0, (cEmActor *)self);
    switch (self->emNo) {
    default:
        if (cEmManage_DarkWorldCk(&D_005864F0))
            self->unk16D8 += 3;
        break;
    case 0x205: case 0x207: case 0x208: case 0x224: case 0x241:
        if (self->unk16D8 - 2 < 4)
            self->unk16D8 = 6;
        break;
    case 0x20F:
        if (self->unk16D8 < 6)
            self->unk16D8 += 6;
        break;
    case 0x211:
        self->unk16D8 = 6;
        break;
    case 0x209: case 0x220: case 0x221: case 0x222: case 0x223: case 0x250: case 0x251:
    case 0x252: case 0x256: case 0x260: case 0x264: case 0x265: case 0x26A: case 0x27E:
        self->unk16D8 = 0;
        break;
    }
    level = cCoreSave_getGameLevel(&D_00569B70);
    switch (level) {
    case 1:
        if (self->unk1760 > 0.0f) {
            self->unk16D8 = 0;
        } else if (self->unk16D8 == 1) {
            UNK175C(self) += self->speedRate;
            if (UNK175C(self) > 150.0f) {
                UNK175C(self) = 0.0f;
                self->unk1760 = 90.0f;
            }
        } else {
            UNK175C(self) = 0.0f;
        }
        break;
    case 2:
        if (self->unk1760 > 0.0f) {
            self->unk16D8 = 0;
        } else if (self->unk16D8 == 2) {
            UNK175C(self) += self->speedRate;
            if (UNK175C(self) > 150.0f) {
                UNK175C(self) = 0.0f;
                self->unk1760 = 90.0f;
            }
        } else {
            UNK175C(self) = 0.0f;
        }
        break;
    default:
        UNK175C(self) = 0.0f;
        break;
    }
    if (self->emFlags & 0x8000) {
        self->emFlags &= ~0x200000;
        if (self->slideTime > 0.0f) {
            cVec *p = &self->unk16B0;

            CVEC_PUT(&self->unk16A0, *p);
        } else {
            cVec *p = Getplayer()->pos;

            CVEC_PUT(&self->unk16A0, *p);
        }
    } else {
        go = ((self->unk17D0 ^ D_007476B0) & 7) == 0;
        switch (self->emNo) {
        case 0x208: case 0x209: case 0x20B: case 0x20E: case 0x211: case 0x213: case 0x217:
        case 0x21C: case 0x21F: case 0x220: case 0x221: case 0x222: case 0x250: case 0x251:
        case 0x252: case 0x256: case 0x260: case 0x264: case 0x265: case 0x26A: case 0x275:
        case 0x276: case 0x278: case 0x279: case 0x27E:
            go = 1;
            break;
        }
        if (self->emFlags2 & 1)
            go = 1;
        self->emFlags2 &= ~1;
        if (go) {
            cVec tgt;

            func_0026F328(self);
            if (self->slideTime > 0.0f) {
                self->emFlags2 &= ~CEM00_FLAG2_STORED_WAIT;
                /* (cGameObj *): the enemy starts with cGameObj's fields. */
                func_002A74E0((cGameObj *)self, &self->unk16B0, 1);
            } else {
                /* &tgt stays in s4 from 0x20F678 to the self-check at 0x20F9F8, as retail's. */
                cVec *t = &tgt;
                float dy;

                VU0_SQC2_VF0_MEM(t, 0);
                dy = Getplayer()->pos->y - self->pos->y;
                if (dy < 0.0f)
                    dy = -dy;
                if (self->playerDist < 9.0f && dy < 1.5f) {
                    cVec *p = Getplayer()->pos;

                    CVEC_PUT(t, *p);
                } else {
                    unsigned int r;

                    t->y = 0.0f;
                    t->z = 0.0f;
                    /* (unsigned int): retail divides unsigned (divu at 0x20F768). */
                    switch (cCoreSave_getGameLevel(&D_00569B70)) {
                    default:
                    case 1: case 2:
                        r = (unsigned int)self->unk17D0 % 3;
                        break;
                    case 3: case 4:
                        r = (unsigned int)self->unk17D0 % 5;
                        break;
                    case 5:
                        r = (unsigned int)self->unk17D0 % 7;
                        break;
                    }
                    switch (r) {
                    case 0:
                        t->x = 0.0f;
                        break;
                    case 1:
                        t->x = 1.0f;
                        t->z = 1.0f;
                        break;
                    case 2:
                        t->x = -1.0f;
                        t->z = 1.0f;
                        break;
                    case 3:
                        t->x = 1.5f;
                        t->z = 1.5f;
                        break;
                    case 4:
                        t->x = -1.5f;
                        t->z = 1.5f;
                        break;
                    case 5:
                        t->x = 2.0f;
                        t->z = 2.0f;
                        break;
                    case 6:
                        t->x = -2.0f;
                        t->z = 2.0f;
                        break;
                    }
                    sceVu0ApplyMatrix(t, Getplayer()->mtx, t);
                    {
                        cVec from;
                        cVec to;
                        cVec hit;

                        CVEC_ZERO(from);
                        CVEC_ZERO(to);
                        CVEC_ZERO(hit);
                        {
                            cVec *p = Getplayer()->pos;

                            CVEC_PUT(&from, *p);
                        }
                        CVEC_PUT(&to, *t);
                        from.y += 0.5f;
                        to.y += 0.5f;
                        if (ChkLine(&from, &to, &hit, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                            cVec push;
                            CVEC_TEMPS;
                            /* &ret_ stays in s5 from 0x20F8F8 to the self-check at
                             * 0x20F9F8, as retail's. */
                            cVec *r = &ret_;

                            CVEC_ZERO(push);
                            CVEC_SUB(&from, &hit);
                            /* operator=, its self-check folded away: push is not ret_
                             * (0x20F918, 0x20F99C) */
                            push.x = ret_.x;
                            push.y = ret_.y;
                            push.z = ret_.z;
                            cVec_unitOf(&tmp_, &push);
                            VU0_LQC2(4, &tmp_, 0);
                            VU0_SQC2_MEM(4, &ret_, 0);
                            push.x = ret_.x;
                            push.y = ret_.y;
                            push.z = ret_.z;
                            CVEC_MUL_SCALAR(push, 0.3f);
                            CVEC_ADD(&hit, &push);
                            CVEC_PUT(t, *r);
                            tgt.y -= 0.5f;
                        }
                    }
                }
                self->emFlags2 &= ~CEM00_FLAG2_STORED_WAIT;
                func_002A74E0((cGameObj *)self, &tgt, 1);
            }
            if (func_002A7CA0((cGameObj *)self, &self->unk16A0))
                self->emFlags2 |= CEM00_FLAG2_STORED_WAIT;
        }
    }
    if (self->phase >= 0xAE)
        self->phase = 0;
    {
        /* Retail reads the phase byte once after the clamp (0x20FA78). */
        unsigned int ph = self->phase;

        EM_PHASE_RUN(&D_003BF1C8, self, ph)
    }
    if (self->emFlags & 0x08008000) {
        if (self->playerDist < 400.0f)
            func_002A87E8((cGameObj *)self, 0);
    } else if (!cEm00_stepFadeIn(self)) {
        if (self->emNo == 0x26A)
            func_00276478(self);
        else
            func_002A87E8((cGameObj *)self, 0);
    }
    self->unk1866 = 0;
    self->hitCount = 0;
    /* (int): the definition takes an int (00178980.c:19). */
    func_0028ED78((int)self);
}

#else
INCLUDE_ASM("asm/nonmatching", func_0020F3C0);
#endif
