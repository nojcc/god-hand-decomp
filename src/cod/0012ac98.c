/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern void cOmWeapon_setThrowPL(cOmWeapon *self, const cVec *v);

#define LOCKON_POS(self) \
    cGameObj_vt((self)->held)->getPos((char *)(self)->held + cGameObj_vt((self)->held)->getPosDelta)

/* Throw the held weapon (sub698) from child part 10 toward the locked-on
 * target, or forward along the player's matrix; actor 0x3AF overrides the
 * launch vector. */
__attribute__((section(".text.pl00_throwHeldWeapon")))
void pl00_throwHeldWeapon(pl00 *self)
{
    int frame[3]; /* 12 bytes at sp+0x0 for cGameObj_childAt's dead store (sw at 0x12ACC8) */
    cVec dir;
    cVec from;
    cVec aim;
    cVec ret;
    cVec tmp;
    cOmBase *part;
    cOmBase *body;
    cVec *p;

    if (self->sub698 == 0) {
        return;
    }
    part = cGameObj_childAt(&self->base, frame, 10);
    if (part == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&dir, 0);
    VU0_SQC2_VF0_MEM(&from, 0);
    CVEC_ASSIGN(from, part->pos);
    if (self->held != 0) {
        cVec *t; /* bound before subtraction so &tmp sits in $s0 across cVec_unitOf; without t, 6
                    insns differ */

        VU0_SQC2_VF0_MEM(&aim, 0);
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            p = LOCKON_POS(self);
            aim.x = p->x;
            aim.y = p->y;
            aim.z = p->z;
            aim.y += 1.0f;
        } else {
            body = cGameObj_childAt(self->held, frame, 0);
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
        t = &tmp;
        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &aim, &from);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &ret, 0);
        dir.x = ret.x;
        dir.y = ret.y;
        dir.z = ret.z;
        cVec_unitOf(&tmp, &dir);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &ret, 0);
        dir.x = ret.x;
        dir.y = ret.y;
        dir.z = ret.z;
        VU0_VSCALE_XYZ_MEM(&dir, 0, 0.7f);
    } else {
        dir.x = 0.0f;
        dir.y = 0.01f;
        dir.z = 0.7f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    if (self->sub698->actorId == 0x3AF) {
        dir.x = 0.0f;
        dir.y = 0.3f;
        dir.z = 0.34f;
        capVu0ApplyMatrixXYZ(&dir, self->base.mtx, &dir);
    }
    CVEC_PUT(self->sub698->pos, from);
    CVEC_PUT(&self->sub698->posA, from);
    cOmWeapon_setThrowPL((cOmWeapon *)self->sub698, &dir);
    self->sub698 = 0;
}
