/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cVec.h"
#include "godhand/pl00.h"
#include "godhand/vu0.h"

void func_00124C30(char *s1, int flag);
struct cGameObj *cEmManage_GetTargetNear(cEmManage *self, cVec *pos, float dir, float range, float angle, void *skip, int arg4);

/* Picks the enemy the player catches (held): kind selects the list of
 * ranges and angles tried in order; returns 1 and sets unk648 when one is
 * found. Uses a single forward goto to share retail's unk648=20/return 1
 * exit (structured break + post-switch test is 441 vs 443 words, 37 diff). */
__attribute__((section(".text.func_00124540")))
int func_00124540(void *arg0, int kind)
{
    pl00 *self = (pl00 *)arg0;
    cVec at;

    if (kind != 2) {
        func_00124C30((char *)self, 1);
        if (self->held != 0)
            goto found;
    }
    switch (kind) {
    case 0:
    default:
        if (self->unk5D8 != 4) {
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.0f, 1.5707964f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 0.5235988f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 6.0f, 0.5235988f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 2.3561945f, 0, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 3.0f, 1.0471976f, 0, 0);
        } else {
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 2.0f, 0.5235988f, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 4.0f, 0.5235988f, 0, 0);
            if (self->held != 0)
                goto found;
            VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
            self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 4.0f, 3.1415927f, 0, 0);
        }
        break;
    case 1:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 8.0f, 0.7853982f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 3.0f, 1.5707964f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 3.0f, 1.5707964f, 0, 0);
        break;
    case 2: {
        cGameObj *nearest;
        cGameObj *other;

        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        nearest = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 4.0f, 0.5235988f, 0, 0);
        self->held = nearest;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        other = cEmManage_GetTargetNear(&D_005864F0, &at, self->base.rot.y, 5.5f, 3.1415927f, nearest, 0);
        if (other != 0)
            self->held = other;
        break;
    }
    case 3:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.0f, 0.7853982f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 3.1415927f, 0, 0, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 30.0f, 3.1415927f, 0, 0, 1);
        break;
    case 4:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 3.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 6.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 9.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 12.0f, 0.7853982f, 0, 2, 1);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 20.0f, 0.5235988f, 0, 2, 1);
        break;
    case 5:
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 2.0f, 0.5235988f, 0, 0, 0);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 0.5235988f, 0, 0, 0);
        if (self->held != 0)
            goto found;
        VU0_LQC2_SQC2_MEM(4, &at, self->base.pos);
        self->held = func_00291010(&D_005864F0, &at, self->base.rot.y, 4.0f, 2.3561945f, 0, 0, 0);
        break;
    }
    if (self->held == 0)
        return 0;
found:
    self->unk648 = 20;
    return 1;
}
