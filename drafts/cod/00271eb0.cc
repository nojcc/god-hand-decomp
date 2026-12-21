/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_00271EB0: same length as retail and the same frame (0x190); what differs is register
 * choice in the prologue (0x271EF4..0x271EFC), the direction subtraction (0x271F38..0x271F60),
 * the first ray's arguments (0x272078, 0x272080, 0x2720A0), the second ray's (0x272210,
 * 0x272220) and the turn (0x2722D0..0x2722F0), and the bit 15 test of the save flags, which
 * retail reads as a byte (lbu 0x15, dsrl 7 at 0x272144 and 0x272354) and this build as lw
 * and andi 0x8000. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"

/* No header declares these; the types are the definition's (src/cod/sound/cSnd.c:31) and the
 * other users' (src/cod/00214de0.c:23 for D_00747A50). */
extern int cSnd_SeCall(cSnd *self, int slot, short key1, int mtx, int idA, int idB);
extern unsigned short D_00747A50;

/* AK_HIT_INFO has no layout in any header (cCollisionSolid.h:251); its word 1 holds the
 * flags this tests (lw 0x4, andi 2 at 0x272114). */
#define HIT_FLAGS(info) (((unsigned int *)(info))[1])

/* cEm00 0x1710 is a float, the fall speed (src/cod/0012c7d0.c:119); cEm00.h:368 types it
 * int. Retail stores 0.5f there with swc1 (0x2722E0). */
#define EM_FALL_SPEED(self) (*(float *)&(self)->unk1710)

/* Method 21 of the enemy's table (vtable + 0xA8), called with four ints after this, as in
 * src/cod/0025adc0.c:219-221 (0x2721C4..0x2721E0). */
typedef int (*EmMethod21)(char *self, int a1, int a2, int a3, int a4);
#define EM_METHOD21(self, a1) \
    CVCALL_FN(self, 21, EmMethod21)(CVCALL_THIS(self, 21), a1, 0, 1, 0)

/* The heading away from the wall: the hit point's angle plus pi (0x2722A0..0x2722B8). */
#define WALL_ANGLE(hit) (capVu0Atan2((hit)->x, (hit)->z) + 3.1415927f)

/* A charge into a wall. The direction from posA to pos (0x271F38..0x271F50) gives the facing
 * for the matrix and diff, the signed turn from rot.y to it (Turn_dest_dir, 0x271FA8), made
 * positive. reach is 2.0 for enemy 0x264, 4.0 when diff is under pi/2; 4.0 for enemy 0x265,
 * 2.0 under pi/2; 0.7 for the others (0x271FC8..0x272050). A ray from posA, 0.8 up, to pos
 * plus (0.3, 0.8, reach * scale.z) turned by the facing is cast first (0x272104), then one
 * with -0.3 (0x272280); when neither hits, it returns 0 (0x272530). On a hit whose word-1
 * flag 2 is set, the enemy turns away from the wall with fall speed 0.5 (0 and step 2 for
 * enemy 0x223), plays sound 0x107 and returns 2 (0x2722A0..0x272330). Otherwise, in area
 * 0x409 with save flag 0x8000 set and the enemy between 7.5 and 12 from (-33, -17, -4) on x
 * and z, it crashes: method 21 with 100, the turn away, effect 0x57, sounds 0xD2 and 0xD3,
 * hitFlash 15, return 1 (0x2723D4..0x2724B0). Else method 21 with 10 and a bounce: stepArg 1
 * when diff is under pi/2, else 0; return 1 (0x2724B4..0x27252C). */
__attribute__((section(".text.func_00271EB0")))
unsigned int func_00271EB0(cEm00 *self)
{
    cVec dir;
    cVec hit;
    cVec line[2];
    float m[4][4];
    float diff;
    float reach;

    CVEC_ZERO(dir);
    CVEC_ZERO(hit);
    {
        cVec *z = line;
        int i = 1;

        do {
            VU0_SQC2_VF0(z, 0x0);
            z++;
        } while (--i != -1);
    }
    {
        CVEC_TEMPS;

        CVEC_SUB(self->pos, &self->posA);
        CVEC_ASSIGN_VEC(dir, ret_);
    }
    /* Declared after the temporaries' block: retail keeps it above them, at sp+0xD0
     * (0x272100). */
    struct AK_HIT_INFO *info;
    {
        float ang = capVu0Atan2(dir.x, dir.z);

        MtxInitRotY(&m[0][0], ang);
        diff = Turn_dest_dir(self->rot.y, ang, 3.1415927f);
    }
    if (diff < 0.0f)
        diff = -diff;
    switch (self->emNo) {
    default:
        reach = 0.7f;
        break;
    case 0x264:
        reach = 2.0f;
        if (diff < 1.5707964f)
            reach = 4.0f;
        break;
    case 0x265:
        reach = 4.0f;
        if (diff < 1.5707964f)
            reach = 2.0f;
        break;
    }
    CVEC_ASSIGN(line[0], &self->posA);
    line[1].x = 0.3f;
    line[1].y = 0.8f;
    line[1].z = reach * self->scale.z;
    line[0].y += 0.8f;
    sceVu0ApplyMatrix(&line[1], m, &line[1]);
    CVEC_ADD_TO(line[1], self->pos);
    if (ChkLine(&line[0], &line[1], 0, &hit, 1, 0x124, &info, 1, 0, 0, 0, 0, 1) != 0) {
        if (HIT_FLAGS(info) & 2) {
            self->rot.y = WALL_ANGLE(&hit);
            self->rot.y = Adjust_theta(self->rot.y);
            EM_FALL_SPEED(self) = 0.5f;
            self->step = 0;
            self->stepArg = 1;
            self->mode = 1;
            self->phase = 3;
            if (self->emNo == 0x223) {
                self->unk1710 = 0;
                self->step = 2;
            }
            /* cSnd_SeCall_2CBA48 takes a struct cObj * (cSnd.h:212); cEm00 starts with one
             * (cEm00.h:221, cGameObj.h:100, cObjBase.h:104). */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x107, (struct cObj *)self, 0, 0, 0, 0);
            return 2;
        }
        {
            cVec c;

            CVEC_ZERO(c);
            int crash = 0;
            if (D_00747A50 == 0x409 && (D_00569B70.data->flags & 0x8000)) {
                float d;

                c.x = -33.0f;
                c.y = -17.0f;
                c.z = -4.0f;
                d = capVu0MagnitudeSqXZ(&c.x, &self->pos->x);
                if (d > 56.25f && d < 144.0f)
                    crash = 1;
            }
            if (crash != 0) {
                EM_METHOD21(self, 100);
                self->rot.y = WALL_ANGLE(&hit);
                self->rot.y = Adjust_theta(self->rot.y);
                SetEffectPos(0, 0x57, 0, self->pos, 1.0f, -1);
                /* cSnd_SeCall takes the position as an int (src/cod/sound/cSnd.c:31). */
                cSnd_SeCall(&D_005FEE00, 2, 0xD2, (int)self->pos, 0, 0);
                cSnd_SeCall(&D_005FEE00, 2, 0xD3, (int)self->pos, 0, 0);
                self->hitFlash = 15.0f;
                self->mode = 1;
                self->phase = 3;
                self->stepArg = 2;
                self->step = 0;
                return 1;
            }
        }
        EM_METHOD21(self, 10);
        if (diff < 1.5707964f) {
            self->mode = 1;
            self->phase = 4;
            self->step = 2;
            self->stepArg = 1;
        } else {
            self->mode = 1;
            self->phase = 4;
            self->step = 2;
            self->stepArg = 0;
        }
        return 1;
    }
    line[1].x = -0.3f;
    line[1].y = 0.8f;
    line[1].z = reach * self->scale.z;
    sceVu0ApplyMatrix(&line[1], m, &line[1]);
    CVEC_ADD_TO(line[1], self->pos);
    if (ChkLine(&line[0], &line[1], 0, &hit, 1, 0x124, &info, 1, 0, 0, 0, 0, 1) != 0) {
        if (HIT_FLAGS(info) & 2) {
            self->rot.y = WALL_ANGLE(&hit);
            self->rot.y = Adjust_theta(self->rot.y);
            EM_FALL_SPEED(self) = 0.5f;
            self->step = 0;
            self->stepArg = 1;
            self->mode = 1;
            self->phase = 3;
            if (self->emNo == 0x223) {
                self->unk1710 = 0;
                self->step = 2;
            }
            /* As above: cEm00 starts with a struct cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x107, (struct cObj *)self, 0, 0, 0, 0);
            return 2;
        }
        {
            cVec c;

            CVEC_ZERO(c);
            int crash = 0;
            if (D_00747A50 == 0x409 && (D_00569B70.data->flags & 0x8000)) {
                float d;

                c.x = -33.0f;
                c.y = -17.0f;
                c.z = -4.0f;
                d = capVu0MagnitudeSqXZ(&c.x, &self->pos->x);
                if (d > 56.25f && d < 144.0f)
                    crash = 1;
            }
            if (crash != 0) {
                EM_METHOD21(self, 100);
                self->rot.y = WALL_ANGLE(&hit);
                self->rot.y = Adjust_theta(self->rot.y);
                SetEffectPos(0, 0x57, 0, self->pos, 1.0f, -1);
                /* As above: the position as an int. */
                cSnd_SeCall(&D_005FEE00, 2, 0xD2, (int)self->pos, 0, 0);
                cSnd_SeCall(&D_005FEE00, 2, 0xD3, (int)self->pos, 0, 0);
                self->hitFlash = 15.0f;
                self->mode = 1;
                self->phase = 3;
                self->stepArg = 2;
                self->step = 0;
                return 1;
            }
        }
        EM_METHOD21(self, 10);
        if (diff < 1.5707964f) {
            self->mode = 1;
            self->phase = 4;
            self->step = 2;
            self->stepArg = 1;
        } else {
            self->mode = 1;
            self->phase = 4;
            self->step = 2;
            self->stepArg = 0;
        }
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00271EB0);
#endif

}
