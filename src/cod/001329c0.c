/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

#define GROUND_STEP     1.5f    /* the floor walk's step along the way */
#define GROUND_RISE     1.0f    /* how far above a floor hit the line starts */

extern char D_005CAE50[];

/* Length of v. */
static __inline__ float cVec_length(cVec *v)
{
    return __builtin_sqrtf(capVu0LengthSq(v));
}

/* Test the line down from above the object's position by drop. When the object moved 1.5 or more
 * across the ground since posA, walk the floor from posA toward pos in 1.5 steps: the line
 * starts 1.0 above posA, raised to 1.0 above each floor func_0012ED60 finds under a step;
 * otherwise it starts 1.0 above pos. The line test (ChkLine) writes the hit point to hit, and
 * to out when out is set. Returns 1 on a hit, else 0. */
__attribute__((section(".text.func_001329C0")))
int func_001329C0(cGameObj *self, cVec *hit, int mask, void *out, float drop)
{
    cVec from;
    cVec to;
    cVec dir;
    cVec ret;
    cVec tmp;
    cVec step;
    float len;
    float dist;
    float top;
    int useOut;

    cVec_zero(&from);
    cVec_zero(&to);
    cVec_zero(&dir);
    /* pos - posA with the operands bound before the zero store, as EM_VEC_SUB (0014e818.c, #156)
     * and cEm00_turnHeadToPlayer (0026a018.c, #162, #177) bind them: retail keeps pos in v1 and
     * &tmp in v0 (0x1329FC). */
    {
        cVec *a_ = self->pos;
        cVec *b_ = &self->posA;

        VU0_SQC2_VF0_MEM(&tmp, 0);
        VU0_VSUB_XYZ_MEM(&tmp, 0, a_, b_);
    }
    VU0_LQC2_SQC2_MEM(4, &ret, &tmp);
    dir.x = ret.x;
    dir.z = ret.z;
    dir.y = 0.0f;
    len = cVec_length(&dir);
    cVec_unitOf(&tmp, &dir);
    VU0_LQC2_SQC2_MEM(4, &ret, &tmp);
    cVec_copy3(&dir, &ret);
    if (len >= GROUND_STEP) {
        top = self->posA.y + GROUND_RISE;
        dist = GROUND_STEP;
        for (;;) {
            VU0_LQC2_SQC2_MEM(4, &step, &dir);
            VU0_VSCALE_XYZ_MEM(&step, 0, dist);
            VU0_LQC2_SQC2_MEM(4, &tmp, &step);
            VU0_LQC2_SQC2_MEM(4, &step, &self->posA);
            VU0_VADD_XYZ_IP(&step, 0, &tmp);
            VU0_LQC2_SQC2_MEM(4, &ret, &step);
            cVec_copy3(&from, &ret);
            from.y = top;
            cVec_copy3(&to, &from);
            to.y -= drop;
            cVec_zero(&ret);
            if (func_0012ED60(D_005CAE50, &from, &to, &ret, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1) != 0)
                top = ret.y + GROUND_RISE;
            dist += GROUND_STEP;
            if (dist >= len)
                break;
        }
        cVec_copy3(&to, self->pos);
        /* from = to: cVec_copy3's body with both pointers bound in the function body, as #156,
         * #162 and #177 bind operands; retail reads to.y and to.z through &to and stores through
         * &from (0x132C84-0x132C90). */
        {
            cVec *s_ = &to;
            cVec *d_ = &from;

            if (d_ != s_) {
                d_->x = s_->x;
                d_->y = s_->y;
                d_->z = s_->z;
            }
        }
        from.y = top;
        to.y -= drop;
    } else {
        cVec_copy3(&to, self->pos);
        /* from = to, bound as above (0x132CD8-0x132CE8). */
        {
            cVec *s_ = &to;
            cVec *d_ = &from;

            if (d_ != s_) {
                d_->x = s_->x;
                d_->y = s_->y;
                d_->z = s_->z;
            }
        }
        from.y += GROUND_RISE;
        to.y -= drop;
    }
    useOut = 0;
    if (out != 0)
        useOut = 1;
    /* (int): ChkLine's prototype (cCollisionSolid.h) types its seventh parameter int; it is out. */
    if (ChkLine(&from, &to, hit, mask, 2, 0x400, (int)out, useOut, 0, 0, 0, 0, 1) != 0)
        return 1;
    return 0;
}
