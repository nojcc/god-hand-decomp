/* sn-2.95.3-136 */
/* func_001B27A8: phase 0 of cOm81's phase table D_003BDD08
 * (asm/data/cod/2BBF80.data.s:2871): a rolling object.
 * - When take is set, unk62C is set and cOmBase_checkDamage returns 1 (0x1B282C): hp drops to
 *   1000 when it is above it (0x1B2838), hitFlash is 30 for kinds 0x1A and 0x1B and 3 otherwise
 *   (0x1B285C), sound 0x6E plays under power 30 and 0x6F otherwise (0x1B28A0), and vel gets
 *   hitVec times a banded sum of the power (0x1B2900..0x1B2AC8).
 * - A line from 1 above pos to 0.01 below it (ChkLine, 0x1B2B90): on a hit (0x1B2B98) pos.y
 *   goes to the hit point and vel gains the slope's downhill direction; otherwise vel.y falls
 *   by 0.02 a frame (0x1B2DE0).
 * - vel is cut to maxSpeed when longer (0x1B2E14), then moves pos and is damped by unk628.
 * - On a wall (ChkCollScrWall, 0x1B2F3C) with vel longer than FLT_EPSILON (0x1B2F60), a line
 *   along vel from posA (ChkLine, 0x1B30DC) that hits a face more than 30 degrees off head-on
 *   (capVu0Cos, 0x1B3144) reflects vel, scaled by unk624; pos.x and pos.z take the wall's hit
 *   point (0x1B3268).
 * - Child 0 rolls by the ground distance over 1.75 (Quaternion_AddRotationAxis, 0x1B3424).
 * - Sound 0x71 fades out when vel's squared length drops under 0.01 (0x1B3478) and starts when
 *   it reaches it (0x1B34B8).
 * What differs from retail: self is kept in s1, not s2; the hp test is slti on 1001, not slt
 * on 1000 in a register (0x1B2838); and the banded sum uses other FP registers. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cCollisionSolid.h"
#include "godhand/cOm81.h"
#include "godhand/cGameObj.h"
#include "godhand/sceVu0.h"
#include "godhand/cEmManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/globals.h"
#include "godhand/libm.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern int cOmBase_checkDamage(cOmBase *self, cDamageTake *take);
extern int cSnd_SeFadeOut(cSnd *self, int handle, short fade);
extern void Quaternion_SetEulerXYZ(float *q, float *euler);
extern void Quaternion_AddRotationAxis(cVec *q, cVec *axis, float angle);
extern void Quaternion_GetEulerXYZ(float *quat, cVec *euler);
/* (0, 1, 0, 1) (asm/data/cod/2BBF80.data.s:2298) */
extern cVec D_003BD8B0;

static __inline__ float cOm81_band(float x, float *lim)
{
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (x < *lim) {
        return x;
    }
    return *lim;
}

__attribute__((section(".text.func_001B27A8")))
void func_001B27A8(cOm81 *self)
{
    /* the frame's vector slots, sp+0x30..0xF0, and the band limits at sp+0x100 */
    struct {
        cVec s30, s40, s50, s60, s70, s80, s90, sA0, sB0, sC0, sD0, sE0, sF0;
        float lim[5];
    } f;
    float rate;
    float len;
    float d;

    rate = cEmManage_GetSpeedRate(&D_005864F0) * D_00747A14;
    if (self->take != 0 && self->unk62C != 0
        && cOmBase_checkDamage(&self->base, self->take) == 1) {
        float power;
        float push;

        if (self->base.hpMax <= 1000) {
            self->base.hp = self->base.hpMax;
        } else {
            self->base.hp = 1000;
        }
        if (self->take->kind == 0x1A) {
            self->base.hitFlash = 30.0f;
        } else if (self->take->kind == 0x1B) {
            self->base.hitFlash = 30.0f;
        } else {
            self->base.hitFlash = 3.0f;
        }
        power = (float)self->take->power; /* cvt.s.w at 0x1B289C */
        if (power < 30.0f) {
            /* cOm81 starts with cGameObj's fields (cOmBase.h:6-7) */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x6E, (cObj *)self, 0, 0, 0, 0);
        } else {
            /* as above */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x6F, (cObj *)self, 0, 0, 0, 0);
        }
        push = 0.0f;
        f.lim[0] = 10.0f;
        push = cOm81_band(power - 0.0f, &f.lim[0]) * 0.015f + push;
        f.lim[1] = 10.0f;
        push = cOm81_band(power - 10.0f, &f.lim[1]) * 0.016f + push;
        f.lim[2] = 10.0f;
        push = cOm81_band(power - 20.0f, &f.lim[2]) * 0.02f + push;
        f.lim[3] = 30.0f;
        push = cOm81_band(power - 30.0f, &f.lim[3]) * 0.03f + push;
        f.lim[4] = 440.0f;
        push = cOm81_band(power - 60.0f, &f.lim[4]) * 0.04f + push;
        CVEC_COPY(f.s30, &self->take->hitVec);
        CVEC_COPY(f.s50, &f.s30);
        CVEC_MUL_SCALAR(f.s50, push);
        CVEC_COPY(f.s40, &f.s50);
        CVEC_ADD_TO(self->vel, &f.s40);
    }

    CVEC_ZERO(f.s30);
    CVEC_ZERO(f.s40);
    CVEC_INIT_XYZ(f.s60, 0.0f, 1.0f, 0.0f);
    CVEC_COPY(f.s70, self->base.pos);
    CVEC_ADD_TO(f.s70, &f.s60);
    CVEC_COPY(f.s50, &f.s70);
    CVEC_INIT_XYZ(f.s80, 0.0f, 0.01f, 0.0f);
    VU0_ZERO_VSUB_XYZ_MEM(&f.s90, 0, self->base.pos, &f.s80);
    CVEC_COPY(f.s70, &f.s90);
    if (ChkLine(&f.s50, &f.s70, &f.s30, &f.s40, 2, 0, 0, 0, 0, 0, 0, 0, 1) != 0) {
        self->base.pos->y = f.s30.y - 0.0f;
        VU0_LQC2(4, &D_003BD8B0, 0);
        VU0_SQC2_MEM(4, &f.sB0, 0);
        cVec_cross(&f.sA0, &f.s40, &f.sB0);
        cVec_unitOf(&f.sC0, &f.sA0);
        CVEC_COPY(f.s90, &f.sC0);
        cVec_cross(&f.sB0, &f.s90, &f.s40);
        cVec_unitOf(&f.sC0, &f.sB0);
        CVEC_COPY(f.sA0, &f.sC0);
        CVEC_INIT_XYZ(f.sB0, 0.0f, 1.0f, 0.0f);
        d = f.sB0.x * f.s40.x + f.sB0.y * f.s40.y + f.sB0.z * f.s40.z;
        if (d < 0.0f) {
            d = 0.0f;
        }
        CVEC_MUL_SCALAR(f.sA0, d * -0.02f * 0.3f);
        CVEC_COPY(f.sC0, &f.sA0);
        CVEC_MUL_SCALAR(f.sC0, rate);
        CVEC_COPY(f.sB0, &f.sC0);
        CVEC_ADD_TO(self->vel, &f.sB0);
    } else {
        self->vel.y += rate * -0.02f;
    }

    if (capVu0LengthSq(&self->vel) > self->maxSpeed * self->maxSpeed) {
        len = __builtin_sqrtf(capVu0LengthSq(&self->vel));
        CVEC_MUL_SCALAR(self->vel, self->maxSpeed / len);
    }
    CVEC_COPY(f.s40, &self->vel);
    CVEC_MUL_SCALAR(f.s40, rate);
    CVEC_COPY(f.s30, &f.s40);
    CVEC_ADD_TO(*self->base.pos, &f.s30);
    CVEC_COPY(f.s50, &self->vel);
    CVEC_MUL_SCALAR(f.s50, self->unk628);
    CVEC_COPY(f.s40, &f.s50);
    CVEC_COPY(f.s50, &f.s40);
    CVEC_MUL_SCALAR(f.s50, rate);
    CVEC_COPY(f.s30, &f.s50);
    VU0_VSUB_XYZ_IP(&self->vel, 0, &f.s30);

    CVEC_ZERO(f.s30);
    /* cOm81 starts with cGameObj's fields (cOmBase.h:6-7) */
    if (ChkCollScrWall((cGameObj *)self, 1.75f, &f.s30, 0, 0, 0, 0) != 0) {
        len = __builtin_sqrtf(capVu0LengthSq(&self->vel));
        if (len > 1.1920929e-7f) {
            CVEC_COPY(f.s50, &self->vel);
            CVEC_MUL_SCALAR(f.s50, 1.0f / len);
            CVEC_COPY(f.s40, &f.s50);
            CVEC_COPY(f.s70, &f.s40);
            CVEC_MUL_SCALAR(f.s70, 1.75f);
            CVEC_COPY(f.s60, &f.s70);
            CVEC_COPY(f.s70, &f.s60);
            CVEC_MUL_SCALAR(f.s70, 2.0f);
            CVEC_COPY(f.s50, &f.s70);
            CVEC_ZERO(f.s60);
            CVEC_INIT_XYZ(f.s80, 0.0f, 1.75f, 0.0f);
            CVEC_COPY(f.s90, &self->base.posA);
            CVEC_ADD_TO(f.s90, &f.s80);
            CVEC_COPY(f.s70, &f.s90);
            CVEC_COPY(f.sB0, &self->base.posA);
            CVEC_ADD_TO(f.sB0, &f.s50);
            CVEC_COPY(f.sA0, &f.sB0);
            CVEC_INIT_XYZ(f.sB0, 0.0f, 1.75f, 0.0f);
            CVEC_COPY(f.sC0, &f.sA0);
            CVEC_ADD_TO(f.sC0, &f.sB0);
            CVEC_COPY(f.s90, &f.sC0);
            if (ChkLine(&f.s70, &f.s90, 0, &f.s60, 1, 0, 0, 0, 0, 0, 0, 0, 1) != 0) {
                f.sC0.x = -f.s60.x;
                f.sC0.y = -f.s60.y;
                f.sC0.z = -f.s60.z;
                f.sC0.w = 1.0f;
                d = f.s40.x * f.sC0.x + f.s40.y * f.sC0.y + f.s40.z * f.sC0.z;
                if (d < capVu0Cos(0.5235988f)) {
                    CVEC_COPY(f.sF0, &f.s60);
                    CVEC_MUL_SCALAR(f.sF0, 2.0f);
                    CVEC_COPY(f.sE0, &f.sF0);
                    CVEC_COPY(f.sF0, &f.sE0);
                    CVEC_MUL_SCALAR(f.sF0, d);
                    CVEC_COPY(f.sD0, &f.sF0);
                    VU0_ZERO_VSUB_XYZ_MEM(&f.sF0, 0, &f.s40, &f.sD0);
                    CVEC_COPY(f.sC0, &f.sF0);
                    f.s40.x = f.sC0.x;
                    f.s40.y = f.sC0.y;
                    f.s40.z = f.sC0.z;
                    CVEC_COPY(f.sE0, &f.s40);
                    CVEC_MUL_SCALAR(f.sE0, len);
                    CVEC_COPY(f.sD0, &f.sE0);
                    CVEC_COPY(f.sE0, &f.sD0);
                    CVEC_MUL_SCALAR(f.sE0, self->unk624);
                    CVEC_COPY(f.sC0, &f.sE0);
                    CVEC_PUT(&self->vel, f.sC0);
                }
            }
        }
        self->base.pos->x = f.s30.x;
        self->base.pos->z = f.s30.z;
    }

    VU0_ZERO_VSUB_XYZ_MEM(&f.s50, 0, self->base.pos, &self->base.posA);
    CVEC_COPY(f.s40, &f.s50);
    d = __builtin_sqrtf(f.s40.x * f.s40.x + f.s40.z * f.s40.z);
    /* the child count's dead store goes to slot 0x60 (0x1B32C8) */
    Quaternion_SetEulerXYZ(&f.s50.x, &cOmBase_childAt(&self->base, (int *)&f.s60, 0)->rot.x);
    f.s40.y = 0.0f;
    cVec_unitOf(&f.s90, &f.s40);
    CVEC_COPY(f.s80, &f.s90);
    VU0_LQC2(4, &D_003BD8B0, 0);
    VU0_SQC2_MEM(4, &f.s90, 0);
    cVec_cross(&f.s70, &f.s80, &f.s90);
    cVec_unitOf(&f.sA0, &f.s70);
    CVEC_COPY(f.s60, &f.sA0);
    Quaternion_AddRotationAxis(&f.s50, &f.s60, -d / 1.75f);
    /* and to slot 0x70 (0x1B3434) */
    Quaternion_GetEulerXYZ(&f.s50.x, &cOmBase_childAt(&self->base, (int *)&f.s70, 0)->rot);

    if (self->rollSe != 0) {
        if (capVu0LengthSq(&self->vel) < 0.010000001f) {
            cSnd_SeFadeOut(&D_005FEE00, self->rollSeHandle, 0x1E);
            self->rollSe = 0;
        }
    } else if (capVu0LengthSq(&self->vel) >= 0.010000001f) {
        /* cOm81 starts with cGameObj's fields (cOmBase.h:6-7) */
        self->rollSeHandle =
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x71, (cObj *)self, 0, 0, 0, 0);
        self->rollSe = 1;
    }
    func_002A87E8((cGameObj *)self, 0); /* as above */
}
#else
INCLUDE_ASM("asm/nonmatching", func_001B27A8);
#endif
