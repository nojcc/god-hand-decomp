/* sn-2.95.3-136, fp_hazard_rules fdiv. */
#include "include_asm.h"
#include "godhand/pl00.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* NON_MATCHING func_0012B618 (sn-2.95.3-136): this body matches only with the
 * 0x30 frame slot as a union of cOmBase_childAt's dead count (sw at
 * 0x12B6E4) and the unit vector's return slot. A union that only shares a
 * stack slot is steering (ruling of 2026-10-22). Block-scoped locals drop the
 * count store: 193 vs 195 words. */
#ifdef NON_MATCHING
extern void cOmThrow_SetThrow(unsigned char *p, float *v);

/* The frame in retail's stack order: the throw direction, the start point,
 * the aim point, the unit vector's return slot, the difference's return slot
 * (later the unit vector itself), then the difference. Retail stores the dead
 * child count of cOmBase_childAt (sw at 0x12B6E4) in the unit vector's slot
 * before that slot is used, so the two share it. */
typedef struct ThrowFrame {
    cVec dir;
    cVec from;
    cVec aim;
    union {
        int count;
        cVec v;
    } ret;
    cVec diff;
    cVec tmp;
} ThrowFrame;

/* The held object's position, through its getPos method. */
#define LOCKON_POS(self) \
    cGameObj_vt((self)->held)->getPos((char *)(self)->held + cGameObj_vt((self)->held)->getPosDelta)

/* Throw sub6A0 toward the locked-on target (at child 0 + 0.5 or getPos + 1.0/1.6),
 * or forward along the player's matrix when nothing is locked on. */
__attribute__((section(".text.func_0012B618")))
void func_0012B618(pl00 *self)
{
    ThrowFrame f;
    cVec *p;
    cOmBase *body;
    cVec *t, *r, *u;    /* bound before each copy, as retail forms them (0x12B788, 0x12B7C8) */

    if (self->sub6A0 == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&f.dir, 0);
    VU0_SQC2_VF0_MEM(&f.from, 0);
    CVEC_ASSIGN(f.from, self->base.pos);
    f.from.y += 1.6f;
    if (self->held != 0) {
        VU0_SQC2_VF0_MEM(&f.aim, 0);
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            p = LOCKON_POS(self);
            f.aim.x = p->x;
            f.aim.y = p->y;
            f.aim.z = p->z;
            f.aim.y += 1.0f;
        } else {
            body = cOmBase_childAt((cOmBase *)self->held, &f.ret.count, 0);
            if (body != 0) {
                CVEC_ASSIGN(f.aim, body->pos);
                f.aim.y += 0.5f;
            } else {
                p = LOCKON_POS(self);
                f.aim.x = p->x;
                f.aim.y = p->y;
                f.aim.z = p->z;
                f.aim.y += 1.6f;
            }
        }
        /* dir = aim - from, then dir = unit(dir), then dir *= 0.7: each result
         * goes through its return slot. Without t, 7 instructions differ;
         * without r, 8; without u, 193 vs 195 words. */
        t = &f.tmp;
        r = &f.diff;
        VU0_ZERO_VSUB_XYZ_TO(&f.tmp, 0, &f.aim, &f.from);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &f.diff, 0);
        if (&f.dir != r) {
            f.dir.x = f.diff.x;
            f.dir.y = f.diff.y;
            f.dir.z = f.diff.z;
        }
        u = &f.ret.v;
        cVec_unitOf(&f.diff, &f.dir);
        VU0_LQC2(4, r, 0);
        VU0_SQC2_MEM(4, &f.ret.v, 0);
        if (&f.dir != u) {
            f.dir.x = f.ret.v.x;
            f.dir.y = f.ret.v.y;
            f.dir.z = f.ret.v.z;
        }
        VU0_VSCALE_XYZ_MEM(&f.dir, 0, 0.7f);
    } else {
        f.dir.x = 0.0f;
        f.dir.y = 0.01f;
        f.dir.z = 0.7f;
        capVu0ApplyMatrixXYZ(&f.dir, self->base.mtx, &f.dir);
    }
    cOmThrow_SetThrow((unsigned char *)self->sub6A0, &f.dir.x);
    CVEC_PUT(self->sub6A0->pos, f.from);
    CVEC_PUT(&self->sub6A0->posA, f.from);
    self->sub6A0 = 0;
}
#else
INCLUDE_ASM("nonmatching", func_0012B618);
#endif
