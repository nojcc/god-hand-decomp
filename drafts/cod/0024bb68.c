/* sn-2.95.3-136 */
/* func_0024BB68. Three words differ: retail negates the Turn_dest result itself
 * (neg.s $f1, $f0 at 0x24BBEC) where this negates the copy, and it addresses the vadd at
 * 0xB0($sp) (0x24BD28, 0x24BD34) while still building &ofs in $v1 before it (0x24BD24);
 * through cVec_add the vadd goes through $v1. */
#include "include_asm.h"
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/gameWork.h"
#include "godhand/sceVu0.h"

#ifdef NON_MATCHING

/* d.xyz += s.xyz, in place. */
static __inline__ void cVec_add(cVec *d, cVec *s)
{
    VU0_VADD_XYZ_IP(d, 0, s);
}

/* For emNo other than 0x220-0x222, return 0 on frames where (frame & 7) differs from
 * unk17D0's low bits (0x24BB98). Return 0 also when the turn toward unk16A0 is more than pi/6
 * (0x24BC08), or when the 0.8 probe ahead hits nothing or a surface without bit 0x20 (0x24BCB4,
 * 0x24BCC0). Otherwise keep a point 0.5 off the wall at pos's y and the angle facing it in
 * unk6D0 and unk6E0, go to phase 0x75 and return 1. */
__attribute__((section(".text.func_0024BB68")))
int func_0024BB68(cEm00 *self)
{
    cVec from;
    cVec to;
    cVec hit;
    cVec normal;
    float mtx[16];
    cVec ofs;
    struct AK_HIT_INFO *info;
    float turn;
    float dist;
    float angle;

    switch (self->emNo) {
    case 0x220:
    case 0x221:
    case 0x222:
        break;
    default:
        if ((D_007474A0.frame & 7) != (self->unk17D0 & 7))
            return 0;
        break;
    }
    turn = Turn_dest(&self->posA.x, self->rot.y, &self->unk16A0.x, 3.1415927f);
    if (turn < 0.0f)
        dist = -turn;
    else
        dist = turn;
    if (0.5235988f < dist)
        return 0;
    cVec_zero(&from);
    cVec_zero(&to);
    cVec_zero(&hit);
    cVec_zero(&normal);
    from.x = 0.0f;
    from.y = 0.5f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.5f;
    to.z = 0.8f;
    cVec_applyMatrix(&from, self->mtx);
    cVec_applyMatrix(&to, self->mtx);
    if (ChkLine(&from, &to, &hit, &normal, 1, 0, &info, 1, 0, 0, 0, 0, 1) == 0
        /* (unsigned int *): AK_HIT_INFO's layout isn't known; retail reads its second word
         * (lw at 0x24BCBC). */
        || (((unsigned int *)info)[1] & 0x20) == 0)
        return 0;
    cVec_zero(&ofs);
    angle = capVu0Atan2(-normal.x, -normal.z);
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = -0.5f;
    MtxInitRotY(mtx, angle);
    cVec_applyMatrix(&ofs, mtx);
    cVec_add(&ofs, &hit);
    ofs.y = self->pos->y;
    cVec_copy3(&self->unk6D0, &ofs);
    self->unk6E0 = angle;
    self->mode = 0;
    self->phase = 0x75;
    self->step = 0;
    self->stepArg = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatching", func_0024BB68);
#endif
