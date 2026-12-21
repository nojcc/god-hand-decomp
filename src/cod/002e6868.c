/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/cNode.h"
#include "godhand/cObjGround.h"

#define GROUND_FADE_DEFAULT  0x1E       /* fade length when fadeInit is 0 */
#define LINK_SCALES          2          /* link flags bit: the link's factor scales the fade */
#define MOT_HIDDEN           2          /* motion objFlags bit set when it is not synced */

extern void func_002FBED0(void *self);
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);
extern void *CopyVec16From20_B62E0(void *dst, char *self);
extern void cNode_setLocalScale(void *self, void *v);
extern int func_00307118(void *p);
extern void Pos_followGroundB(char *self);
extern void cOmBase_dropTest(void *self);
extern void func_002E7098(void *self);
extern void UpdateObjByIndexedOp_2FBE50(void *self);
extern int func_002FB060(char *self);

static inline int notGround(cObjGround *self)
{
    return !(self->g.byte[0] & GROUND_ON);
}

static inline int linkOn(cObjGround *self)
{
    cObjLink *q = self->link;
    if (q) {
        if (q->owner->objFlags >= 0) {
            if (func_00307118(q) == 1)
                return 1;
        } else {
            self->link = 0;
        }
    }
    return 0;
}

/* The ground effect object's step. Off the ground it runs its ground mode: 0 follows the ground,
 * 1 drop-tests, 2 calls func_002E7098, any other updates the object and returns (0x2E68BC..
 * 0x2E68EC). On the ground, a pending GROUND_FADE starts the fade at fadeInit frames, or
 * GROUND_FADE_DEFAULT for 0 (0x2E68FC..0x2E692C). Then, with a motion node that
 * func_002FB060 accepts, it copies the position, scale, rotation and colour to it and scales
 * its alpha by the fade left and by a LINK_SCALES link's factor (0x2E6950..0x2E6AC8); otherwise
 * it sets MOT_HIDDEN on the motion node. */
__attribute__((section(".text.func_002E6868")))
void func_002E6868(cObjGround *self)
{
    cVec v;
    cVec w;
    cObjSimple *o;
    float scale;
    cObjLink *q;

    func_002FBED0(self);
    if (notGround(self)) {
        switch (self->groundMode) {
        case 0:
            Pos_followGroundB((char *)self);
            break;
        case 1:
            cOmBase_dropTest(self);
            break;
        case 2:
            func_002E7098(self);
            break;
        default:
            UpdateObjByIndexedOp_2FBE50(self);
            return;
        }
    } else if (self->g.word & GROUND_FADE) {
        if (self->fadeInit)
            self->fadeLen = self->fadeInit;
        else
            self->fadeLen = GROUND_FADE_DEFAULT;
        self->g.word &= ~GROUND_FADE;
    }
    if (self->mot && func_002FB060((char *)self)) {
        o = self->mot;
        StoreVecFromFieldB0_2B6160(&v, self);
        cVec_copy3(o->pos, &v);
        CopyVec16From20_B62E0(&v, (char *)self);
        v.z = v.x;
        cNode_setLocalScale(self, &v);
        func_002B60D0(&w, self);
        cVec_copy3(&self->mot->rot, &w);
        cVec_copy3(&self->mot->scale, &v);
        self->mot->tint.x = self->color[0];
        self->mot->tint.y = self->color[1];
        self->mot->tint.z = self->color[2];
        self->mot->tint.w = self->color[3];
        scale = 1.0f;
        if (self->fadeLen) {
            int a = self->fadeLen;
            scale = (float)(a - self->fadePos) / (float)a;
        }
        if (linkOn(self) == 1) {
            q = self->link;
            if ((q->flags >> 1) & 1)
                scale *= q->factor;
        }
        self->mot->tint.w *= scale;
    } else {
        /* Retail writes here even when mot is 0, which lands at address 0x250. */
        self->mot->objFlags |= MOT_HIDDEN;
    }
}
