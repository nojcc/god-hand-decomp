/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00Fn.h"
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cModelFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/motion.h"

extern float D_003BD484;
extern float D_003BD478;
extern void Add_nullspeedDir(cObjBase *self, float yaw);
extern void cEm00_startJumpSetup(cEm00 *self);

__attribute__((section(".text.func_0010C5A8")))
void func_0010C5A8(pl00 *self)
{
    cVec d;
    CVEC_TEMPS;
    float dist;
    unsigned char st;

    CVEC_ZERO(d);
    if (*(short *)((char *)self + 0x54A) <= 0)
        *(short *)((char *)self + 0x54A) = 1;

    CVEC_SET_SUB(d, (cVec *)self->base.pos, (cVec *)((char *)self + 0x630));

    FPU_SQRT_S(dist, d.x * d.x + d.z * d.z);
    *(float *)((char *)self + 0x674) = dist * 0.04f;

    st = *(unsigned char *)((char *)self + 0x2F6);
    switch (st) {
    case 0: {
        int motA, motB;

        *(short *)((char *)self + 0x5E0) = 0;
        *(short *)((char *)self + 0x5E2) = 0;
        Obj0000_Clear_Fields_640_648_124E58(self);
        if (D_005CB010 != 0 || *(unsigned char *)((char *)self + 0x2F7) != 0) {
            char *t = *(char **)((char *)self + 0x304);
            motA = *(int *)(t + 0x6B4) + (int)t;
            motB = *(int *)(t + 0x6B8) + (int)t;
            *(unsigned char *)((char *)self + 0x2F7) = 1;
        } else {
            char *t = *(char **)((char *)self + 0x304);
            motA = *(int *)(t + 0x68) + (int)t;
            motB = *(int *)(t + 0x6C) + (int)t;
        }
        if (*(void **)((char *)self + 0x6A0) != 0) {
            char *t = *(char **)((char *)self + 0x304);
            char *t2;
            func_002A8578(*(void **)((char *)self + 0x6A0),
                          *(int *)(t + 0x4B4) + (int)t,
                          *(int *)(t + 0x4B8) + (int)t,
                          0xA, 0.0f, 0, 0);
            t2 = *(char **)((char *)self + 0x304);
            motA = *(int *)(t2 + 0x4AC) + (int)t2;
            motB = *(int *)(t2 + 0x4B0) + (int)t2;
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, 0, 0);
        (*(unsigned char *)((char *)self + 0x2F6))++;
    }
    case 1:
        if (D_005CB010 != 0 || *(unsigned char *)((char *)self + 0x2F7) != 0) {
            *(float *)((char *)self + 0x5A8) = 1.6f;
            SetMotionStep(self, 1.6f);
        }
        if (*(void **)((char *)self + 0x6A0) != 0) {
            *(float *)((char *)self + 0x5A8) = 1.3f;
            SetMotionStep(self, 1.3f);
        }
        *(float *)((char *)self + 0x15F0) = D_003BD484;
        if (*(int *)((char *)self + 0x5D8) != 4) {
            if (*(unsigned char *)((char *)self + 0x61F) != 0) {
                float delta = *(float *)((char *)self + 0x608) - 0.52359879f;
                if (delta < 0.0f)
                    delta = 0.0f;
                delta *= 0.4f;
                if (D_003BD478 < delta)
                    delta = D_003BD478;
                if (*(float *)((char *)self + 0x604) < 0.0f)
                    delta = -delta;
                self->base.rot.y += delta;
                self->base.rot.y = Adjust_theta(self->base.rot.y);
            }
            moveMotion(self);
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        } else {
            self->base.rot.y += Turn_dest_dir(self->base.rot.y, *(float *)((char *)self + 0x15FC), 0.39269909f);
            self->base.rot.y = Adjust_theta(self->base.rot.y);
            moveMotion(self);
            cModel_calcNullPart((cModel *)self);
            Add_nullspeedDir((cObjBase *)self, *(float *)((char *)self + 0x15FC));
        }
        break;
    }

    if (*(unsigned char *)((char *)self + 0x61F) != 0) {
        if (10000.0f <= *(float *)((char *)self + 0x60C))
            *(unsigned char *)((char *)self + 0x1602) = 2;
        if (*(unsigned char *)((char *)self + 0x2F7) != 0 && D_005CB010 == 0)
            *(unsigned int *)((char *)self + 0x15F4) |= 0x8000;
    }

    if (func_00123938(self, 0) == 0)
        cEm00_startJumpSetup((cEm00 *)self);
}
