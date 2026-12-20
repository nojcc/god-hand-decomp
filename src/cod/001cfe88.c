/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"
#include "godhand/cGameObj.h"
#include "godhand/cModelFn.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/player.h"

/* CVEC_SET_SUB of cVec.h with tmp_ zeroed in its own statement, as 0014e818.c
 * and 00262aa8.c define it. The pointers a_ and b_ then live one instruction
 * longer, which gives retail's registers ($a0 for the player's position at
 * 0x1CFF48, $v0 for the address of tmp_ at 0x1CFF68). */
#define EM_VEC_SUB(d, a, b)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* The stack slot at sp+0x10: the child count cOmBase_childAt writes
 * (0x1CFF14), later the unit vector (0x1CFFFC). */
union ThrowFrame {
    int count;
    cVec unit;
};

/* Let go of the weapon and send it toward the player. EmWeaponHolder_dropWeapons
 * (001169d8.c:36) calls it for each weapon it drops. With a holder, posA takes
 * the holder's position; then the weapon is drawn solid (as drawSolid does,
 * 002a87e8.c:10), loses its holder and its fall speed. Without a collision body
 * (child 0, tested at 0x1CFF28) that is all. With one, the body is parented to
 * the weapon with no rotation, the parts are recomputed, vel becomes the unit
 * vector from the weapon to the player, and the weapon enters phase 0xD when
 * alt is 0, 0xE otherwise (0x1D0058). */
__attribute__((section(".text.func_001CFE88")))
void func_001CFE88(cOmWeapon *self, int alt)
{
    cVec dir;
    union ThrowFrame f;
    CVEC_TEMPS;
    cGameObj *pl;
    cGameObj *holder;
    cOmBase *body;
    /* The holder's position, then &vel. A pointer of its own for &vel loads
     * all three floats before the first store; retail loads z after storing y
     * (0x1D0040..0x1D0054). */
    cVec *p;

    pl = Getplayer();
    CVEC_ZERO(dir);
    holder = self->parent;
    if (holder != 0) {
        cVec *d;

        d = &self->base.posA;
        p = holder->pos;
        if (d != p) {
            d->x = p->x;
            d->y = p->y;
            d->z = p->z;
        }
    }
    self->base.tint.w = 1.0f;
    self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    self->parent = 0;
    self->fallSpeed = 0.0f;
    body = cOmBase_childAt(&self->base, &f.count, 0);
    if (body != 0) {
        /* The body's owner is its cParts parent (cOmBase.h:8-9). */
        body->parent = (struct cParts *)&self->base;
        body->rot.x = 0.0f;
        body->rot.y = 0.0f;
        body->rot.z = 0.0f;
        /* The record starts with cModel's fields (cObj.h:33, through CGAMEOBJ_FIELDS). */
        cModel_calcParts((struct cModel *)self);
        EM_VEC_SUB(dir, pl->pos, self->base.pos);
        {
            cVec *u = &f.unit;

            cVec_unitOf(&ret_, &dir);
            CVEC_COPY(f.unit, &ret_);
            if (&dir != u) {
                dir.x = f.unit.x;
                dir.y = f.unit.y;
                dir.z = f.unit.z;
            }
        }
        CVEC_MUL_SCALAR(dir, 1.0f);
        {
            cVec *s;

            p = &self->vel;
            s = &dir;
            if (p != s) {
                p->x = s->x;
                p->y = s->y;
                p->z = s->z;
            }
        }
        /* Both arms store all four state bytes: with one store of a phase
         * local, stepArg is stored before the branch, where retail stores it
         * after (0x1D0064). */
        if (!alt) {
            self->base.mode = 0;
            self->base.phase = 0xD;
            self->base.step = 0;
            self->base.stepArg = 0;
        } else {
            self->base.mode = 0;
            self->base.phase = 0xE;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
    }
}
