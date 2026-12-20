/* sn-2.95.3-136 */
/* func_00139FF8: the player camera's follow step; its only caller is cPlCamera_update
 * (src/cod/00138358.c:31).
 * - The unk518 wait counter counts down while nonzero (0x13A044).
 * - target eases toward the pose object's offset point, raised by unk510, at the player's
 *   unk15F0 rate (0x13A0AC).
 * - A line 1 ahead of the player (ChkLine, 0x13A1CC); with no hit (0x13A1D4) a second line
 *   drops from there (0x13A234), and its hit (0x13A23C) sets the drop: unk514 eases toward
 *   -1.5 times the drop.
 * - eye eases toward the rotated pose behind target (0x13A2DC..0x13A328), lowered by unk510
 *   and raised by unk514; up is copied from D_003BD8B0.
 * - Three probes around target, two turned by +-D_003BD534 (0x13A528, 0x13A570).
 * - fov is unk510 * 15 + 31, capped at 45; with flags528 bit 1 (0x13A5F8) the eye's ground
 *   distance, scaled between D_003BD538 and D_003BD53C and clamped to 31..45, can raise it.
 *   base.fov eases toward it by 0.1.
 * - lift: a held object that is free (0x13A6F4, 0x13A724) and within 3 of the player on
 *   the ground (0x13A760) gives half its height above the player; the player's child 0
 *   (0x13A7E8) can raise it to its height less 1.5; lift is clamped to 0..3 (0x13A840)
 *   and stored in unk510.
 * - rate is D_003BD544, and 0 with unk51C cleared in state 6 or with byte 0x2F4 set
 *   (0x13A864, 0x13A87C) or while unk518 waits (0x13A894).
 * - With a free held object (0x13A8AC, 0x13A8D4): mode is Rnd() & 1 when unk51C is 0
 *   (0x13A8E8) and unk51C becomes 15; mode is 0 without unk690 (0x13A904), otherwise 1 when
 *   func_00291010 finds a target and mode is 0 (0x13A94C); state 17 (0x13A964, 0x13A980)
 *   or unk510 over 1 make it 1; an actor kind 0x200..0x2FF (0x13A9E0) picks it by emNo
 *   through table D_0041D980 (0x13AA00), with func_00275D68 choosing 10 or 7 for 0x264
 *   (0x13AA2C), and anything else makes it 1; func_0012CA60 (0x13AA54) makes it 9 and
 *   clears unk51C.
 * - The player's 0x15F4 bits set mode 8 (0x13AA6C) and 13 (0x13AA88) with unk51C 15, and
 *   mode 4 with unk51C 1 (0x13AAA4). A mode of 14 or more becomes 0 (0x13AAC4).
 * - While unk51C counts down (0x13AAD4) the pose eases toward mode's row of D_003BD548,
 *   D_003BD5F0 and D_003BD698 at rate; otherwise toward nextPose, with rotOfs.y offset by
 *   D_003BD6D0, or D_003BD6D4 when unk690 is set and the player is idle or in state 3 or 6
 *   or has byte 0x2F4 set (0x13ACB0..0x13AD14).
 * What differs from retail: retail spills the eye pointer to 0x1EC, ours to 0x1E8
 * (0x13A61C); retail stores the 45 bound to 0x1E0 and clamps z with bc1f (0x13A67C..0x13A6A0),
 * ours keeps it in a register and uses bc1tl and bc1fl; D_003BD544 (0x13A6EC) and
 * D_003BD6D0 (0x13ACAC) load before the store ahead of Getplayer instead of in its delay
 * slot; and some FP registers differ. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cPlCamera.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cEmManage.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/angle.h"
#include "godhand/capVu0.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/fpu.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* Types as defined (001004c8.c:44, 00100280.c:17, 000000.c:1527, 0012ca60.c:99,
 * 00275d68.c:4); the calls cast the player and the held object to them. */
extern int IsStateVal6_10B5C8(cObj *a0);
extern int IsStateVal3_10B620(cObj *a0);
extern int IsStateVal17_10B648(cObj *a0);
extern int IsStateByteIdle_10B5F0(unsigned char *a0);
extern int Obj0000_Get_Byte_2F4_EQ_1_10B5B8(cObj *a0);
extern int func_0012CA60(char *a0);
extern int func_00275D68(char *self);

extern float D_003BD530;
extern float D_003BD534;
extern float D_003BD538;
extern float D_003BD53C;
/* Retail reloads mode after each float store to the pose (0x13AB5C, 0x13AB78 .. 0x13ABE8),
 * so its type aliases float. */
extern union {
    unsigned int mode;
    float f;
} D_003BD540;
extern float D_003BD544;
extern float D_003BD548[][3];
extern float D_003BD5F0[][3];
extern float D_003BD698[];
extern float D_003BD6D0;
extern float D_003BD6D4;
/* (0, 1, 0), copied into up (asm/data/cod/2BBF80.data.s:2298). */
extern cVec D_003BD8B0;

/* Getplayer returns a cGameObj (player.h:31); the player is a pl00 (held at 0x640, read
 * at 0x13A6F0). */
#define PLCAM_PL() ((pl00 *)Getplayer())
/* cPlCamera.h types unk510 and unk514 as int; retail reads them with lwc1 (0x13A0BC,
 * 0x13A26C). */
#define PLCAM_F510(c) (*(float *)&(c)->unk510)
#define PLCAM_F514(c) (*(float *)&(c)->unk514)
/* unk518 is char[4] in cPlCamera.h; retail reads it as a word and counts it down
 * (0x13A040). */
#define PLCAM_WAIT(c) (*(int *)(c)->unk518)

typedef struct CamFrame {
    float m[4][4];
    cVec hit;
    cVec at;
    cVec ahead;
    cVec probe;
    cVec ofs;
    cVec back;
    cVec rot;
    cVec e0;
    cVec dir;
    cVec v100;
    cVec look;
    cVec ret;
    cVec tmp;
    cVec side[3];
    float m2[4][4];
    cVec t;
    cVec q[2];
} CamFrame;

static __inline__ cVec *cPlCam_heldPos(cGameObj *h)
{
    /* getPosDelta is a byte offset (precedent: 0012b618.cc). */
    return cGameObj_vt(h)->getPos((char *)h + cGameObj_vt(h)->getPosDelta);
}

static __inline__ long cPlCam_bit(long v, int n)
{
    return (v >> n) & 1;
}

static __inline__ unsigned char cPlCam_isFree(cGameObj *obj)
{
    if ((obj->objFlags & 0xE0000000) == 0)
        return 1;
    return 0;
}

static __inline__ float cPlCam_min(float a, float *b)
{
    if (a < *b)
        return a;
    return *b;
}

__attribute__((section(".text.func_00139FF8")))
void func_00139FF8(struct cPlCamera *self)
{
    CamFrame f;
    float hi;
    pl00 *pl;
    float t;
    float drop;
    float len;
    float s;
    float fov;
    float lift;
    float rate;
    cGameObj *held;
    cGameObj *body;
    cVec *p;

    pl = PLCAM_PL();
    cVec_zero(&f.hit);
    if (PLCAM_WAIT(self) != 0)
        PLCAM_WAIT(self)--;
    t = PLCAM_PL()->unk15F0;
    cVec_zero(&f.at);
    MtxInitRotVec(f.m, &self->pose.obj->rot.x, 0);
    f.m[3][0] = self->pose.obj->pos->x;
    f.m[3][1] = self->pose.obj->pos->y;
    f.m[3][2] = self->pose.obj->pos->z;
    sceVu0ApplyMatrix(&f.at, f.m, &self->pose.ofs);
    self->base.target.x = self->base.target.x * t + f.at.x * (1.0f - t);
    self->base.target.y =
        self->base.target.y * t + (f.at.y + PLCAM_F510(self)) * (1.0f - t);
    self->base.target.z = self->base.target.z * t + f.at.z * (1.0f - t);

    cVec_zero(&f.ahead);
    cVec_zero(&f.probe);
    f.ahead.x = 0.0f;
    f.ahead.y = 0.0f;
    f.ahead.z = 1.0f;
    held = Getplayer();
    drop = 0.0f;
    cVec_applyMatrix(&f.ahead, held->mtx);
    f.ahead.y = Getplayer()->pos->y + 1.0f;
    CVEC_ASSIGN(f.probe, Getplayer()->pos);
    f.probe.y += 0.3f;
    if (ChkLine(&f.probe, &f.ahead, &f.hit, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1) != 1) {
        f.probe.x = f.ahead.x;
        f.probe.y = f.ahead.y;
        f.probe.z = f.ahead.z;
        f.probe.y = Getplayer()->pos->y - 1.0f;
        if (ChkLine(&f.ahead, &f.probe, &f.hit, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1)
            drop = f.hit.y - Getplayer()->pos->y;
        drop *= -1.5f;
    }
    PLCAM_F514(self) = PLCAM_F514(self) * 0.8f + drop * 0.2f;

    cVec_zero(&f.ofs);
    cVec_zero(&f.back);
    cVec_set4(&f.rot, self->pose.obj->rot.x + self->pose.rotOfs.x,
              self->pose.obj->rot.y + self->pose.rotOfs.y, self->pose.obj->rot.z, 1.0f);
    Adjust_theta_vec(&f.rot.x);
    MtxInitRotVec(f.m, &f.rot.x, 0);
    f.m[3][0] = f.at.x;
    f.m[3][1] = f.at.y;
    f.m[3][2] = f.at.z;
    f.back.x = 0.0f;
    f.back.y = 0.0f;
    f.back.z = -self->pose.dist;
    sceVu0ApplyMatrix(&f.ofs, f.m, &f.back);
    self->base.eye.x = self->base.eye.x * t + f.ofs.x * (1.0f - t);
    self->base.eye.y = self->base.eye.y * t +
                       (f.ofs.y + PLCAM_F514(self) - PLCAM_F510(self) * 0.6f) * (1.0f - t);
    self->base.eye.z = self->base.eye.z * t + f.ofs.z * (1.0f - t);
    {
        cVec *d = &self->up;
        cVec *u = &D_003BD8B0;

        d->x = u->x;
        d->y = u->y;
        d->z = u->z;
    }

    cVec_zero(&f.e0);
    cVec_zero(&f.dir);
    cVec_zero(&f.v100);
    CVEC_COPY(f.look, self->pose.obj->pos);
    f.look.y += self->pose.ofs.y;
    VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &self->base.eye, &self->base.target);
    VU0_LQC2(4, &f.tmp, 0);
    VU0_SQC2_MEM(4, &f.ret, 0);
    f.dir.x = f.ret.x;
    f.dir.y = f.ret.y;
    f.dir.z = f.ret.z;
    FPU_SQRT_S(len, f.dir.x * f.dir.x + f.dir.y * f.dir.y + f.dir.z * f.dir.z);
    s = (len + D_003BD530) / len;
    f.dir.x *= s;
    f.dir.y *= s;
    f.dir.z *= s;

    cVec_zero(&f.ret);
    {
        cVec *v = f.side;
        int n;

        for (n = 2; n != -1; n--) {
            cVec_zero(v);
            v++;
        }
    }
    CVEC_COPY(f.t, &self->base.target);
    CVEC_ADD_TO(f.t, &f.dir);
    CVEC_COPY(f.tmp, &f.t);
    f.side[0].x = f.tmp.x;
    f.side[0].y = f.tmp.y;
    f.side[0].z = f.tmp.z;
    f.ret.x = 0.0f;
    f.ret.y = D_003BD534;
    f.ret.z = 0.0f;
    MtxInitRotVec(f.m2, &f.ret.x, 0);
    sceVu0ApplyMatrix(&f.side[1], f.m2, &f.dir);
    CVEC_ADD_TO(f.side[1], &self->base.target);
    f.ret.x = 0.0f;
    f.ret.y = -D_003BD534;
    f.ret.z = 0.0f;
    MtxInitRotVec(f.m2, &f.ret.x, 0);
    sceVu0ApplyMatrix(&f.side[2], f.m2, &f.dir);
    CVEC_ADD_TO(f.side[2], &self->base.target);
    {
        cVec *v = f.q;
        int n;

        for (n = 1; n != -1; n--) {
            cVec_zero(v);
            v++;
        }
    }

    fov = PLCAM_F510(self) * 15.0f + 31.0f;
    if (fov > 45.0f)
        fov = 45.0f;
    /* Retail zero-extends flags528 (lwu, 0x13A5F8). */
    if (cPlCam_bit((unsigned int)self->flags528, 1)) {
        float z;

        VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &self->base.eye, Getplayer()->pos);
        CVEC_COPY(f.t, &f.tmp);
        FPU_SQRT_S(z, f.t.x * f.t.x + f.t.z * f.t.z);
        z = (z - D_003BD538) / (D_003BD53C - D_003BD538);
        hi = 45.0f;
        if (z < 31.0f)
            z = 31.0f;
        z = cPlCam_min(z, &hi);
        if (fov < z)
            fov = z;
    }
    self->base.fov = self->base.fov * 0.9f + fov * 0.1f;

    lift = 0.0f;
    rate = D_003BD544;
    if (PLCAM_PL()->held != 0 &&
        cPlCam_isFree(PLCAM_PL()->held) == 1) {
        p = cPlCam_heldPos(PLCAM_PL()->held);
        if (capVu0MagnitudeSqXZ(&p->x, &Getplayer()->pos->x) < 9.0f) {
            p = cPlCam_heldPos(PLCAM_PL()->held);
            s = p->y - Getplayer()->pos->y;
            lift = s * 0.5f;
        }
    }
    /* childAt returns a cOmBase (cGameObj.h:201), read here for its pos; its count goes
     * to the frame slot f.t (0x13A7C0..0x13A7E8). */
    body = (cGameObj *)cGameObj_childAt(Getplayer(), (int *)&f.t, 0);
    if (body != 0) {
        s = body->pos->y - 1.5f - Getplayer()->pos->y;
        if (lift < s)
            lift = s;
    }
    if (lift < 0.0f)
        lift = 0.0f;
    if (lift > 3.0f)
        lift = 3.0f;
    PLCAM_F510(self) = lift;

    if (IsStateVal6_10B5C8((cObj *)Getplayer()) != 0 ||
        Obj0000_Get_Byte_2F4_EQ_1_10B5B8((cObj *)Getplayer()) != 0) {
        self->unk51C = 0;
        rate = 0.0f;
    }
    if (PLCAM_WAIT(self) != 0) {
        self->unk51C = 0;
        rate = 0.0f;
    }
    if (pl->held != 0) {
        unsigned char free = cPlCam_isFree(pl->held);

        if (free == 1) {
            if (self->unk51C == 0)
                D_003BD540.mode = Rnd() & 1;
            self->unk51C = 15;
            if (pl->unk690 != 0) {
                CVEC_COPY(f.t, pl->base.pos);
                /* unk690 is a cEm00 (pl00.h:76); func_00291010 takes a cObj
                 * (cEmManage.h:200). */
                if (func_00291010(&D_005864F0, &f.t, pl->base.rot.y, 8.0f, 3.1415927f,
                                  (struct cObj *)pl->unk690, 0, 0) != 0 &&
                    D_003BD540.mode == 0)
                    D_003BD540.mode = 1;
            } else {
                D_003BD540.mode = 0;
            }
            if (IsStateVal17_10B648((cObj *)Getplayer()) != 0)
                D_003BD540.mode = 1;
            if (IsStateVal17_10B648((cObj *)Getplayer()) != 0)
                D_003BD540.mode = 1;
            if (PLCAM_F510(self) > 1.0f)
                D_003BD540.mode = 1;
            held = PLCAM_PL()->held;
            if (cGameObj_idInRange(held, 0x200, 0x300) & 0xFF) {
                switch (held->emNo) {
                case 0x204: case 0x205: case 0x206: case 0x207: case 0x208: case 0x209:
                case 0x218: case 0x21F: case 0x220: case 0x221: case 0x222: case 0x224:
                case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B: case 0x22C:
                case 0x22D: case 0x22E: case 0x22F: case 0x241: case 0x243: case 0x244:
                case 0x246: case 0x247: case 0x24A: case 0x24B: case 0x24F: case 0x250:
                case 0x251: case 0x275: case 0x276: case 0x278: case 0x279:
                    D_003BD540.mode = 2;
                    break;
                case 0x260:
                    D_003BD540.mode = 5;
                    break;
                case 0x223:
                    D_003BD540.mode = 6;
                    break;
                case 0x264:
                    if (func_00275D68((char *)held) != 0)
                        D_003BD540.mode = 10;
                    else
                        D_003BD540.mode = 7;
                    break;
                case 0x265:
                    D_003BD540.mode = 11;
                    break;
                case 0x26A:
                    D_003BD540.mode = 12;
                    break;
                }
            } else {
                D_003BD540.mode = 1;
            }
            if (func_0012CA60((char *)pl) != 0) {
                D_003BD540.mode = 9;
                self->unk51C = 0;
            }
        }
    }
    if (Obj0000_IsSet_Field_15F4_Bit_100000_12CA48(pl) != 0) {
        D_003BD540.mode = 8;
        self->unk51C = 15;
    }
    if (Obj0000_IsSet_Field_15F4_Bit_1000000_12CED8(pl) != 0) {
        D_003BD540.mode = 13;
        self->unk51C = 15;
    }
    if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530(pl) != 0) {
        self->unk51C = 1;
        D_003BD540.mode = 4;
    }
    if (D_003BD540.mode >= 14)
        D_003BD540.mode = 0;
    if (self->unk51C != 0) {
        self->unk51C--;
        self->pose.ofs.x = self->pose.ofs.x * rate + D_003BD548[D_003BD540.mode][0] * (1.0f - rate);
        self->pose.ofs.y = self->pose.ofs.y * rate + D_003BD548[D_003BD540.mode][1] * (1.0f - rate);
        self->pose.ofs.z = self->pose.ofs.z * rate + D_003BD548[D_003BD540.mode][2] * (1.0f - rate);
        self->pose.rotOfs.x =
            self->pose.rotOfs.x * rate + D_003BD5F0[D_003BD540.mode][0] * (1.0f - rate);
        self->pose.rotOfs.y =
            self->pose.rotOfs.y * rate + D_003BD5F0[D_003BD540.mode][1] * (1.0f - rate);
        self->pose.rotOfs.z =
            self->pose.rotOfs.z * rate + D_003BD5F0[D_003BD540.mode][2] * (1.0f - rate);
        self->pose.dist = self->pose.dist * rate + D_003BD698[D_003BD540.mode] * (1.0f - rate);
    } else {
        float extra;

        self->pose.ofs.x = self->pose.ofs.x * rate + self->nextPose.ofs.x * (1.0f - rate);
        self->pose.ofs.y = self->pose.ofs.y * rate + self->nextPose.ofs.y * (1.0f - rate);
        self->pose.ofs.z = self->pose.ofs.z * rate + self->nextPose.ofs.z * (1.0f - rate);
        self->pose.rotOfs.x =
            self->pose.rotOfs.x * rate + self->nextPose.rotOfs.x * (1.0f - rate);
        self->pose.rotOfs.z =
            self->pose.rotOfs.z * rate + self->nextPose.rotOfs.z * (1.0f - rate);
        self->pose.dist = self->pose.dist * rate + self->nextPose.dist * (1.0f - rate);
        extra = D_003BD6D0;
        if (PLCAM_PL()->unk690 != 0 &&
            (IsStateByteIdle_10B5F0((unsigned char *)Getplayer()) != 0 ||
             IsStateVal3_10B620((cObj *)Getplayer()) != 0 ||
             IsStateVal6_10B5C8((cObj *)Getplayer()) != 0 ||
             Obj0000_Get_Byte_2F4_EQ_1_10B5B8((cObj *)Getplayer()) != 0))
            extra = D_003BD6D4;
        self->pose.rotOfs.y =
            self->pose.rotOfs.y * rate + (self->nextPose.rotOfs.y + extra) * (1.0f - rate);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00139FF8);
#endif
