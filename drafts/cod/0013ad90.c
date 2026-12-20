/* NON_MATCHING func_0013AD90 (sn-2.95.3-136, fp_hazard_rules fdiv,mtc1): same length as
 * retail. Still differs: the store of the adjusted heading (0x13B124) comes after the loads of
 * the pose's x rotation here, before them in retail; and the float registers of the eye
 * blend and the up vector (0x13B1C0..0x13B23C) are allocated differently. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cPlCamera.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/fpu.h"
#include "godhand/cVec.h"

extern cCollisionScroll D_005CAE50;
extern float D_003BD6DC; /* the lock-on heading, read and written at 0x13B068..0x13B14C */
extern float D_003BD6D8; /* added to the eye distance (loaded at 0x13B2CC) */

/* cPlCamera.h types 0x510 and 0x514 as int and 0x518 as char[4]; retail reads the first two
 * with lwc1 (0x13AE3C, 0x13AFE8) and the third with lw (0x13ADC0). */
#define PLCAM_F510(c) (*(float *)&(c)->unk510)
#define PLCAM_F514(c) (*(float *)&(c)->unk514)
#define PLCAM_WAIT(c) (*(int *)(c)->unk518)
/* GameWork word 0, which gameWork.h leaves in pad000; bits 8 and 4 turn the heading
 * (0x13B0B0, 0x13B0D8). */
#define GW_KEYS (*(int *)D_007474A0.pad000)

/* The stack frame from 0x30, in retail's order. up (0x13B1EC) and dir (0x13B240) share
 * 0xE0. */
typedef struct CamFrame {
    float m[4][4];
    cVec hit;
    cVec at;
    cVec ahead;
    cVec probe;
    cVec ofs;
    cVec back;
    cVec rot;
    union {
        cVec up;
        cVec dir;
    } u;
    cVec look;
    cVec ret;
    cVec tmp;
} CamFrame;

/* 1 while none of the top three object flags is set (0x13B040..0x13B05C). The unsigned char
 * result makes the compiler build the 0/1 with a branch, as cMovie.h:68 says. */
static __inline__ unsigned char cGameObj_isFree(cGameObj *obj)
{
    if ((obj->objFlags & 0xE0000000) == 0)
        return 1;
    return 0;
}

/* The lock-on camera: count down the wait, blend the target toward the pose object, probe
 * the ground ahead of the player, turn the heading, blend the eye and the fov. */
__attribute__((section(".text.func_0013AD90")))
void func_0013AD90(struct cPlCamera *self)
{
    CamFrame f;
    float t;
    float drop;
    cGameObj *pl;
    float len;
    float s;
    float fov;

    cVec_zero(&f.hit);
    /* A wait still running counts down (0x13ADC4). */
    if (PLCAM_WAIT(self) != 0)
        PLCAM_WAIT(self)--;
    /* Getplayer returns a cGameObj; unk15F0 is pl00's (pl00.h:98). */
    t = ((pl00 *)Getplayer())->unk15F0;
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
    /* pl keeps the zeroing of drop after the call, where retail has it (0x13AEA0); set
     * before the call, drop is loaded from ahead.x. */
    pl = Getplayer();
    drop = 0.0f;
    cVec_applyMatrix(&f.ahead, pl->mtx);
    f.ahead.y = Getplayer()->pos->y + 1.0f;
    CVEC_ASSIGN(f.probe, Getplayer()->pos);
    f.probe.y += 1.0f;
    /* No wall between the player and the point ahead (0x13AF50): probe straight down from
     * that point, and a floor hit (0x13AFB8) gives the drop below the player. */
    if (func_0012ED60(&D_005CAE50, &f.probe, &f.ahead, &f.hit, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                      1) != 1) {
        /* Retail stores probe.y twice (0x13AF64, 0x13AFA8). */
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
    cVec_zero(&f.rot);
    /* Holding a free object (0x13B02C, 0x13B05C): turn the heading toward the pose's.
     * Otherwise key bits 8 and 4 nudge it by 5 degrees (0x13B0B4, 0x13B0DC), and pad bit
     * 0x400 snaps it to the player's (0x13B104). held is pl00's (pl00.h:67). */
    if (((pl00 *)Getplayer())->held != 0 &&
        cGameObj_isFree(((pl00 *)Getplayer())->held) == 1) {
        D_003BD6DC += Turn_dest_dir(D_003BD6DC,
                                    Adjust_theta(self->pose.obj->rot.y + self->pose.rotOfs.y),
                                    0.049087387f);
    } else {
        if (GW_KEYS & 8)
            D_003BD6DC += 0.08726646f;
        if (GW_KEYS & 4)
            D_003BD6DC -= 0.08726646f;
        if (D_007474A0.padBtn & 0x400)
            D_003BD6DC = Getplayer()->rot.y;
    }
    D_003BD6DC = Adjust_theta(D_003BD6DC);
    f.rot.x = Adjust_theta(self->pose.obj->rot.x + self->pose.rotOfs.x);
    f.rot.y = D_003BD6DC;
    f.rot.z = 0.0f;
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
    CVEC_INIT_XYZ(f.u.up, 0.0f, 1.0f, 0.0f);
    CVEC_PUT(&self->up, f.u.up);

    /* Retail builds look (0x13B250..0x13B268) and the scaled eye-to-target vector in dir
     * (0x13B240..0x13B31C) and reads neither before returning. */
    cVec_zero(&f.u.dir);
    CVEC_COPY(f.look, self->pose.obj->pos);
    f.look.y += self->pose.ofs.y;
    VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &self->base.eye, &self->base.target);
    VU0_LQC2(4, &f.tmp, 0);
    VU0_SQC2_MEM(4, &f.ret, 0);
    f.u.dir.x = f.ret.x;
    f.u.dir.y = f.ret.y;
    f.u.dir.z = f.ret.z;
    FPU_SQRT_S(len, f.u.dir.x * f.u.dir.x + f.u.dir.y * f.u.dir.y + f.u.dir.z * f.u.dir.z);
    s = (len + D_003BD6D8) / len;
    f.u.dir.x *= s;
    f.u.dir.y *= s;
    f.u.dir.z *= s;
    /* The fov grows with 0x510 and stops at 45 (0x13B318). */
    fov = PLCAM_F510(self) * 15.0f + 31.0f;
    if (fov > 45.0f)
        fov = 45.0f;
    self->base.fov = self->base.fov * 0.9f + fov * 0.1f;
}
#else
INCLUDE_ASM("asm/nonmatching", func_0013AD90);
#endif
