/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00Fn.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"

typedef struct SwingFrame {
    int count;
    char unk04[0xC];
    float inv[16];
    cVec push;
    cVec ret;
    cVec tmp;
} SwingFrame;

#define SWING_PART  0x1D
#define SWING_MAX   0.5235988f
#define SWINGFRAME_OFFSET(field) ((int)&((SwingFrame *)0)->field)

static __inline__ void cVec_load4(const cVec *a)
{
    VU0_LQC2(4, a, 0);
}

/* Swing child part 0x1D of the hanging-accessory enemies in response to the
 * previous frame's transformed tip vector (unk1590) and angular speed (gotoPos.x). */
__attribute__((section(".text.func_0028CB90")))
void func_0028CB90(cEm00 *self)
{
    SwingFrame f;
    cParts *part;
    float len;
    float a;

    switch (self->emNo) {
    case 0x21A:
    case 0x21B:
    case 0x21C:
    case 0x21D:
    case 0x21E:
    case 0x225:
    case 0x22C:
    case 0x22D:
    case 0x22E:
    case 0x22F:
    case 0x248:
    case 0x249:
    case 0x24C:
    case 0x24D:
    case 0x24E:
    case 0x252:
        break;
    default:
        return;
    }
    part = (cParts *)cOmBase_childAt((cOmBase *)self, &f.count, SWING_PART);
    if (part == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&f.push, 0);
    MtxInverse(f.inv, part->mtx);
    {
        cVec *t = &f.tmp;

        cVec_load4(&self->unk1590);
        VU0_SQC2(4, &f, SWINGFRAME_OFFSET(tmp));
        sceVu0ApplyMatrix(t, f.inv, t);
        VU0_LQC2(4, t, 0);
    }
    VU0_SQC2(4, &f, SWINGFRAME_OFFSET(ret));
    f.push.x = f.ret.x;
    f.push.y = f.ret.y;
    f.push.z = f.ret.z;
    FPU_SQRT_S(len, f.push.x * f.push.x + f.push.z * f.push.z);
    a = -capVu0Atan2(f.push.y, len);
    if (a > SWING_MAX) {
        a = SWING_MAX;
    }
    if (a < -SWING_MAX) {
        a = -SWING_MAX;
    }
    part->rot.x += a * 0.5f;
    part->rot.x += self->gotoPos.x;
    if (part->rot.x > SWING_MAX) {
        part->rot.x = SWING_MAX;
        self->gotoPos.x = 0.0f;
    }
    if (part->rot.x < -SWING_MAX) {
        part->rot.x = -SWING_MAX;
        self->gotoPos.x = 0.0f;
    }
    self->gotoPos.x *= 1.0f - self->speedRate * 0.2f;
    self->gotoPos.x += -part->rot.x * 0.5f * self->speedRate;
    f.push.x = 0.0f;
    f.push.y = 0.0f;
    f.push.z = 0.03f;
    cVec_applyMatrix(&f.push, part->mtx);
    cVec_copy3(&self->unk1590, &f.push);
}
