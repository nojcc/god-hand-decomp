/* NON_MATCHING func_00260B30 (sn-2.95.3-136, fp_hazard_rules mtc1, extern_jtbl D_00443FD0
 * D_00443FF0). Still differs: retail pads 19 of its 26 div.s sites with two nops and leaves
 * seven bare (0x261050, 0x2610D0, 0x2617C4, 0x261938, 0x261A24, 0x261D14, 0x2626B8), which
 * no fp_hazard_rules value gives; and the three rot copies into dir load y before storing x
 * (retail 0x2612AC, 0x26140C, 0x2622D8). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cDamageGive.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cVec.h"
#include "godhand/cCamera.h"
#include "godhand/rand.h"

extern int D_00747A34;
extern cVec D_00747B00;

extern void cDamageGive_SetDmgGiveHitVecDir(cDamageGive *self, cVec *dir);
/* (char *)self at each call: the definition takes char * (src/cod/00100378.c:26). */
extern void func_00260A10(char *this, int idx, float *dst);

/* One load of the give for both stores (0x260CF0..0x260D30). */
static __inline__ void giveSetParams(cDamageGive *g, short unk44, int unk40)
{
    g->unk40 = unk40;
    g->unk44 = unk44;
}

/* d = *s; (operator= with this bound, then s, copied through both: each component's
 * load and store stay paired, 0x261298..0x2612BC). Goes into cVec.h if this matches. */
#define CVEC_ASSIGN_PP(d, s)                                    \
    {                                                           \
        cVec *d_ = &(d);                                        \
        cVec *s_ = (s);                                         \
                                                                \
        if (d_ != s_) {                                         \
            d_->x = s_->x;                                      \
            d_->y = s_->y;                                      \
            d_->z = s_->z;                                      \
        }                                                       \
    }
#define PI_12 0.2617994f
#define PI_6  0.5235988f

/* When the current motion ends or loops, sets up the enemy's attack volumes
 * for the attack setup of that motion's parameter set: offsets, radii, the
 * hit setup, the push direction, the volume scale and the frames each stays
 * active. */
__attribute__((section(".text.func_00260B30")))
void func_00260B30(cEm00 *self)
{
    cVec ofs;
    cVec scale;
    cVec dir;
    int frame[3];
    cOmBase *child;
    int setup;
    int power;
    int kind;
    int unk0C;
    short unk10;

    /* The (cDamageUnit *) casts: a give starts with cDamageUnit's fields
     * (CDAMAGE_UNIT_FIELDS), and the unit functions take a cDamageUnit. */
    if ((self->seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) == 0)
        return;
    CVEC_ZERO(ofs);
    CVEC_ZERO(scale);
    CVEC_ZERO(dir);
    if (self->seqFlags & GAMEOBJ_MOTION_LOOP) {
        setup = self->atk[1].setup;
        power = self->atk[1].power;
        kind = self->atk[1].kind;
        unk0C = self->atk[1].unk0C;
        unk10 = self->atk[1].unk10;
    } else {
        setup = self->atk[0].setup;
        power = self->atk[0].power;
        kind = self->atk[0].kind;
        unk0C = self->atk[0].unk0C;
        unk10 = self->atk[0].unk10;
    }
    if (self->emNo == 0x23B)
        power = 0;
    switch (self->emNo) {
    case 0x250:
    case 0x251:
        if (self->emFlags2 & 0x10)
            power += power / 2;
        break;
    case 0x256:
    case 0x27E:
        if (self->emFlags2 & 0x04000000)
            power += power / 2;
        break;
    }
    if (self->unk16EC != 0)
        power += power / 2;
    power = (int)((float)power * self->unk76C);
    if (D_00747A34 & 0x800)
        power = (int)((float)power * 0.8f);

    ofs.x = 0.0f;
    ofs.y = 1.3f;
    ofs.z = 0.0f;
    cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
    ofs.x = 0.0f;
    ofs.y = 1.3f;
    ofs.z = 0.75f;
    cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[0].give, &ofs);
    ofs.x = 0.0f;
    ofs.y = 1.3f;
    ofs.z = 0.75f;
    cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[1].give, &ofs);
    self->emFlags |= 0x100000;
    giveSetParams(self->give[0].give, unk10, unk0C);
    giveSetParams(self->give[1].give, unk10, unk0C);
    giveSetParams(self->give[2].give, unk10, unk0C);
    giveSetParams(self->give[3].give, unk10, unk0C);

    /* the mirrored enemy swings the other way */
    switch (setup) {
    case 4:
        if (self->unk17C3 != 0)
            setup = 5;
        break;
    case 5:
        if (self->unk17C3 != 0)
            setup = 4;
        break;
    case 8:
        if (self->unk17C3 != 0)
            setup = 9;
        break;
    case 9:
        if (self->unk17C3 != 0)
            setup = 8;
        break;
    case 7:
        if (self->unk17C3 != 0)
            setup = 6;
        break;
    case 6:
        if (self->unk17C3 != 0)
            setup = 7;
        break;
    }

    switch (setup) {
    case 0:
    default:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.7f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 4:
        func_00260A10((char *)self, 0xE, &ofs.x);
        ofs.y = 1.0f / self->scale.y;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 5:
        func_00260A10((char *)self, 8, &ofs.x);
        ofs.y = 1.0f / self->scale.y;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 8:
        func_00260A10((char *)self, 0x18, &ofs.x);
        ofs.y = 1.0f / self->scale.y;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 9:
        func_00260A10((char *)self, 0x14, &ofs.x);
        ofs.y = 1.0f / self->scale.y;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 1:
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 1.0f;
        scale.y = 0.5f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0xC:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.6f;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 1.0f;
        scale.y = 0.5f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 2:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.7f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.7f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 3:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.5f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    /* retail has no break here: setup 7 sets up its volume and then setup 6's */
    case 7:
        func_00260A10((char *)self, 0x14, &ofs.x);
        ofs.y = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
    case 6:
        func_00260A10((char *)self, 0x18, &ofs.x);
        ofs.y = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0xA:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        CVEC_ASSIGN_PP(dir, &self->rot);
        if (irand() & 1)
            dir.y += PI_12;
        else
            dir.y -= PI_12;
        dir.y = Adjust_theta(dir.y);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &dir);
        scale.x = 0.7f;
        scale.y = 2.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0xB:
        if (self->unk17C3 != 0)
            ofs.x = -0.75f;
        else
            ofs.x = 0.75f;
        ofs.y = 1.0f;
        ofs.z = 0.0f;
        child = cOmBase_childAt((cOmBase *)self, frame, 0);
        if (child != 0)
            ofs.y = child->pos->y - self->pos->y - 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        CVEC_ASSIGN_PP(dir, &self->rot);
        if (irand() & 1)
            dir.y += PI_12;
        else
            dir.y -= PI_12;
        dir.y = Adjust_theta(dir.y);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &dir);
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0xD:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 2.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.5f;
        scale.y = 1.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0xF:
        ofs.x = 0.0f;
        ofs.y = 0.3f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[1].give, &ofs);
        self->give[1].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[1].give, self->give[1].colIdx,
                                        0.7f);
        self->give[1].give->power = 0;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[1].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[1].give, &self->rot);
        break;
    case 0x10:
        ofs.x = 0.0f;
        ofs.y = 0.3f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[1].give, &ofs);
        self->give[1].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[1].give, self->give[1].colIdx,
                                        1.0f);
        self->give[1].give->power = 0;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[1].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[1].give, &self->rot);
        break;
    case 0x1E:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 3.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x1F:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.9f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 0.9f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x20:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1.3f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 1.3f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x21:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 4.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 4.0f;
        scale.y = 2.0f;
        scale.z = 4.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x11:
        ofs.x = 0.0f;
        ofs.y = 0.3f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[0].give, &ofs);
        self->give[0].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[0].give, self->give[0].colIdx,
                                        0.5f);
        self->give[0].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[0].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[0].give, &self->rot);
        break;
    case 0x12:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.5f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.3f;
        scale.y = 1.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x13:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 0.3f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x14:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.0f;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.5f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x15:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.5f;
        ofs.z = 2.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.5f;
        scale.y = 0.5f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x16:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 1.0f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x17:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.5f;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 1.0f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x18:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 2.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.5f;
        scale.y = 1.0f;
        scale.z = 4.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x19:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 3.5f;
        scale.y = 1.0f;
        scale.z = 3.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x1A:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 0.5f;
        scale.y = 2.0f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x1B:
        self->give[2].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[2].give, self->give[2].colIdx,
                                        2.0f);
        self->give[2].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[2].give, &D_00747B00);
        break;
    case 0x1C:
        self->give[2].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[2].give, self->give[2].colIdx,
                                        1.5f);
        self->give[2].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[2].give, &D_00747B00);
        break;
    case 0x1D:
        self->give[2].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[2].give, self->give[2].colIdx,
                                        3.0f);
        self->give[2].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[2].give, &D_00747B00);
        break;
    case 0x22:
        self->give[2].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[2].give, self->give[2].colIdx,
                                        1.5f);
        self->give[2].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[2].give, &D_00747B00);
        break;
    case 0x23:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 2.0f;
        scale.y = 1.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x24:
        ofs.x = 0.0f;
        ofs.y = 0.5f;
        ofs.z = -1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[0].give, &ofs);
        self->give[0].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[0].give, self->give[0].colIdx,
                                        0.7f);
        self->give[0].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[0].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[0].give, &self->rot);
        break;
    case 0x25:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y * 0.8f;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 1.5f;
        scale.y = 0.8f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x26:
        ofs.x = 0.5f;
        ofs.y = 0.0f;
        ofs.z = 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 0.5f;
        scale.y = 2.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x27:
        ofs.x = -0.5f;
        ofs.y = 0.0f;
        ofs.z = 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 0.5f;
        scale.y = 2.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x28:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 1.0f;
        scale.y = 2.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x29:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 2.2f;
        scale.y = 1.0f;
        scale.z = 2.2f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2A:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[3].give, &D_00747B00);
        scale.x = 2.2f;
        scale.y = 2.0f;
        scale.z = 2.2f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2B:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 1.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 3.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2C:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 2.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 4.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2D:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 2.5f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 4.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2E:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 3.0f;
        scale.y = 0.3f;
        scale.z = 3.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x2F:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x30:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x31:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x32:
        CVEC_ASSIGN_PP(dir, &self->rot);
        if (irand() & 1)
            dir.y += PI_6;
        else
            dir.y -= PI_6;
        dir.y = Adjust_theta(dir.y);
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.75f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &dir);
        scale.x = 1.5f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x34:
        func_00260A10((char *)self, 5, &ofs.x);
        ofs.y = 1.0f / self->scale.y;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x35:
        func_00260A10((char *)self, 5, &ofs.x);
        ofs.y = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x36:
        ofs.x = 1.0f;
        ofs.y = 0.0f;
        ofs.z = 1.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.0f;
        scale.y = 2.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x37:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 0.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 3.0f;
        scale.y = 2.0f;
        scale.z = 3.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x33:
    case 0x38:
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = 2.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 1.0f;
        scale.y = 2.0f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x39:
        ofs.x = 0.0f;
        ofs.y = 1.0f / self->scale.y;
        ofs.z = 2.0f;
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 4.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    case 0x3A:
        self->give[2].give->kind = kind;
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give[2].give, self->give[2].colIdx,
                                        3.5f);
        self->give[2].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[2].give, 1);
        cDamageGive_SetDmgGiveHitVec(self->give[2].give, &D_00747B00);
        break;
    case 0x3B:
        func_00260A10((char *)self, 0x10, &ofs.x);
        CVEC_MUL_SCALAR(ofs, 1.0f / self->scale.y);
        cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[3].give, &ofs);
        self->give[3].give->kind = kind;
        self->give[3].give->power = power;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give[3].give, 1);
        cDamageGive_SetDmgGiveHitVecDir(self->give[3].give, &self->rot);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->give[3].give, &scale);
        break;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_00260B30);
#endif
