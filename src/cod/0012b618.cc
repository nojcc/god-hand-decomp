/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/pl00.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern void cOmThrow_SetThrow(unsigned char *p, float *v);

/* The held object's position, through its getPos method. */
#define LOCKON_POS(self) \
    cGameObj_vt((self)->held)->getPos((char *)(self)->held + cGameObj_vt((self)->held)->getPosDelta)

/* Throw sub6A0 toward the locked-on target (at child 0 + 0.5 or getPos + 1.0/1.6),
 * or forward along the player's matrix when nothing is locked on. */
__attribute__((section(".text.func_0012B618")))
void func_0012B618(pl00 *self)
{
    cVec dir;
    cVec from;
    cVec *p;

    if (self->sub6A0 == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&dir, 0);
    VU0_SQC2_VF0_MEM(&from, 0);
    CVEC_ASSIGN(from, self->base.pos);
    from.y += 1.6f;
    if (self->held != 0) {
        cVec aim;

        VU0_SQC2_VF0_MEM(&aim, 0);
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            p = LOCKON_POS(self);
            aim.x = p->x;
            aim.y = p->y;
            aim.z = p->z;
            aim.y += 1.0f;
        } else {
            /* C++ block scoping shares 0x30($sp) between childAt's dead count
             * (int frame[4]; int frame[1] gives 193 vs 195 words) and ret below
             * (plain C gives 31 diffs). */
            int frame[4];
            cOmBase *body;

            body = cOmBase_childAt((cOmBase *)self->held, frame, 0);
            if (body != 0) {
                CVEC_ASSIGN(aim, body->pos);
                aim.y += 0.5f;
            } else {
                p = LOCKON_POS(self);
                aim.x = p->x;
                aim.y = p->y;
                aim.z = p->z;
                aim.y += 1.6f;
            }
        }
        /* dir = aim - from, then dir = unit(dir), then dir *= 0.7: each result
         * goes through its return slot. Without t, 7 words differ; without r,
         * 8; without u, 193 vs 195 words; binding u before cVec_unitOf gives
         * 20 words off; dropping either self-check gives 194/191 vs 195 words. */
        {
            cVec ret;
            cVec diff;
            cVec tmp;
            cVec *t = &tmp;
            cVec *r = &diff;
            cVec *u;

            VU0_ZERO_VSUB_XYZ_TO(&tmp, 0, &aim, &from);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &diff, 0);
            if (&dir != r) {
                dir.x = diff.x;
                dir.y = diff.y;
                dir.z = diff.z;
            }
            u = &ret;
            cVec_unitOf(&diff, &dir);
            VU0_LQC2(4, r, 0);
            VU0_SQC2_MEM(4, &ret, 0);
            if (&dir != u) {
                dir.x = ret.x;
                dir.y = ret.y;
                dir.z = ret.z;
            }
            VU0_VSCALE_XYZ_MEM(&dir, 0, 0.7f);
        }
    } else {
        dir.x = 0.0f;
        dir.y = 0.01f;
        dir.z = 0.7f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    cOmThrow_SetThrow((unsigned char *)self->sub6A0, &dir.x);
    CVEC_PUT(self->sub6A0->pos, from);
    CVEC_PUT(&self->sub6A0->posA, from);
    self->sub6A0 = 0;
}

}
