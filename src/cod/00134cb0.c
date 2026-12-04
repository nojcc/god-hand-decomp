/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"

/* Sphere a of unit ua against sphere b of unit ub, in the ground plane: 0 when they don't touch.
 * Else push ua's owner out by its share of the depth, unless its priority is 0, and return 1.
 * self is not read. */
__attribute__((section(".text.func_00134CB0")))
int func_00134CB0(cCollisionSolidManage *self, cCollisionSolidManageUnit *ua, cCollisionSolidObj *a,
                  cCollisionSolidManageUnit *ub, cCollisionSolidObj *b)
{
    cVec ca;
    cVec cb;
    cVec push;
    cVec *q;
    float dx;
    float dz;
    float reach;
    float distSq;
    float dist;
    float depth;
    float keep;

    VU0_LQC2_SQC2_MEM(4, &ca, &a->unk60);
    VU0_LQC2_SQC2_MEM(4, &cb, &b->unk60);
    /* Reading cb.z through q = &cb preserves retail's addiu $v0, $sp, 0x10;
     * reading cb.z by name drops to 87 vs 90 words (75 differing insns). */
    q = &cb;
    dx = cb.x - ca.x;
    dz = q->z - ca.z;
    reach = a->radius + b->radius;
    distSq = dx * dx + dz * dz;
    if (reach * reach < distSq)
        return 0;
    FPU_SQRT_S(dist, distSq);
    depth = reach - dist;
    if (ua->priority == 0)
        return 1;
    if (ua->priority == ub->priority)
        keep = ub->share;
    else if (ub->priority < ua->priority)
        keep = 1.0f;
    else
        keep = 0.0f;
    sceVu0SubVector(&push, &ca, &cb);
    sceVu0Normalize(&push, &push);
    sceVu0ScaleVector(&push, &push, depth);
    ua->owner->pos->x += push.x - push.x * (1.0f - keep);
    ua->owner->pos->z += push.z - push.z * (1.0f - keep);
    return 1;
}
