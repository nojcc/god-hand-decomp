/* sn-2.95.3-136 */
/* The player's frame step: slot 10 of pl00's method table D_0041D220 (the word at D_0041D274;
 * src/cod/00107ec8.c:36 installs the table at 0x214), called by MoveObj (jalr at 0x30F164).
 * Returns at once while D_00747A78 is negative (0x108AEC) or a hit stop runs (0x108B00).
 * Otherwise it keeps both sticks' squared lengths and angles with their edge flags (0x108B30,
 * 0x108C54), counts down the counters at 0x5F8, 0x621..0x628, 0x15D0 and 0x5FC (KillEffect kind 5
 * when 0x5FC runs out, 0x108E18), sets unk600 to 1.2..2.4 for a byte of 2..8 (table D_0041B920;
 * the byte is GameWork's 0x5B1, or D_005864F0's 0x5B4 while D_00569B70's flag 0x4000000 or
 * D_003C2F84->unk14 is set, 0x108E3C), sets counters to 3 for pad bits (0x108F24..0x108FAC),
 * stores the camera heading in unk15F8 (0x109078) and prints it and unk15FC (0x1090B8,
 * 0x1090EC). Then it picks unk690 with func_00291010 (0x1091CC..0x109274), calls entry mode of
 * D_003BD0B8 (0x109384), turns the damage unit's three collisions off while unk1603 is set and
 * on otherwise (0x1093C0), runs the wall test unless unk15F4 has 0x2000 or 0x1000 (0x109480)
 * and the ground test unless it has 0x80 (0x1094F8), steps pos.y by unk1608 and keeps it on the
 * ground (0x10954C..0x1095E8), lowers the first child's anchor by D_003BD470 (0x1097B8), and
 * stores vel, unk630, posA and the vitals (0x1097E0..0x109890).
 * Still differs from retail in four spots: retail adds the low half of D_007474A0 to s0, kept
 * from 0x108C2C, where ours loads the high half again (0x108E24); the two capVu0Atan2 argument
 * loads come in the other order (0x109064..0x10906C); the lui of D_00462FC0 sits on the other
 * side of the call to func_00123460 (0x1092A4..0x1092B8); and the vel copy loads and stores in
 * another order (0x10980C..0x10981C). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/pl00.h"
#include "godhand/gameWork.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDamageManage.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cHeatSys.h"
#include "godhand/cScenario.h"
#include "godhand/DispMgr.h"
#include "godhand/cModelFn.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern char D_003BD0B8[];
extern float D_003BD468;
extern float D_003BD46C;
extern float D_003BD470;
extern char D_0041B900[];
extern char D_0041B910[];
extern void KillEffect(void *a0, int a1, int a2);
extern void cEm00_updateSlotCooldown(void *self);
extern void printf_2E0D60(int a, int b, int c, int d, int e, int f, char *format, ...);
extern void func_00123460(pl00 *self);
extern void func_00109928(pl00 *self);
extern void DmgObj_stopDamageVolumes(pl00 *self);
extern void cDamageUnit_SetDamageCollActive_1FD610(char *a0, int id, int on);
extern void FxObj_updateStateEffect(pl00 *self);
extern void func_001236E8(pl00 *self);
extern void func_00123908(pl00 *self);
extern void cObjBase_SetSeqEffect(void *a0);
extern void func_00123160(pl00 *self);
extern void ClearLinkedTarget_12CC00(pl00 *self);

/* d = *s; (operator= with this bound first, then the argument, xyz only: retail sets up
 * &unk630 before &posA, 0x109820..0x109824) */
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

__attribute__((section(".text.func_00108AB0")))
void func_00108AB0(pl00 *self)
{
    cVec dir;
    CVEC_TEMPS;
    cVec unit;
    struct AK_HIT_INFO *wall;
    struct AK_HIT_INFO *ground;
    float prev;
    int ok;
    float b;
    int btn;
    float y;
    float k;
    unsigned char lv;
    int flags;
    cOmBase *child;
    char *e;
    int i8;
    int f0;
    int type;
    int arg;
    void (*fp)(void *);
    long entry;
    int costume;

    if (GAMEWORK_AT(flags5D8) < 0)
        return;
    if (cDamageManage_CkHitStop(&D_00574380) != 0)
        return;
    prev = self->unk60C;
    self->unk60C = D_007474A0.axis[0] * D_007474A0.axis[0]
                   + D_007474A0.axis[1] * D_007474A0.axis[1];
    b = self->unk604 = capVu0Atan2(-D_007474A0.axis[0], D_007474A0.axis[1]);
    if (b < 0.0f)
        b = -b;
    self->unk608 = b;
    if (prev <= 100.0f && self->unk60C > 100.0f)
        self->unk61C = 1;
    else
        self->unk61C = 0;
    if (prev <= 10000.0f && self->unk60C > 10000.0f)
        self->unk61D = 1;
    else
        self->unk61D = 0;
    if (self->unk60C > 100.0f)
        self->unk61F = 1;
    else
        self->unk61F = 0;

    prev = self->unk618;
    self->unk618 = D_007474A0.axis[2] * D_007474A0.axis[2]
                   + D_007474A0.axis[3] * D_007474A0.axis[3];
    b = self->unk610 = capVu0Atan2(-D_007474A0.axis[2], D_007474A0.axis[3]);
    if (b < 0.0f)
        b = -b;
    self->unk614 = b;
    if (prev <= 100.0f && self->unk618 > 100.0f)
        self->unk61E = 1;
    else
        self->unk61E = 0;
    if (self->unk618 > 100.0f)
        self->unk620 = 1;
    else
        self->unk620 = 0;

    if (self->unk5F8 != 0)
        self->unk5F8--;
    else
        self->unk5F4 = 0;
    if (self->unk626 != 0)
        self->unk626--;
    if (self->unk621 != 0)
        self->unk621--;
    if (self->unk622 != 0)
        self->unk622--;
    if (self->unk623 != 0)
        self->unk623--;
    if (self->unk624 != 0)
        self->unk624--;
    if (self->unk625 != 0)
        self->unk625--;
    if (self->unk627 != 0)
        self->unk627--;
    if (self->unk628 != 0)
        self->unk628--;
    if (self->unk15D0 != 0.0f)
        self->unk15D0 -= 1.0f;
    self->unk674 = 0.0f;
    if (self->unk5FC != 0) {
        self->unk5FC--;
        if (self->unk5FC <= 0)
            KillEffect(Getplayer(), 5, 2);
    }

    /* (unsigned char *): GameWork has no byte at 0x5B1, room's high byte; retail reads it
     * alone (lbu at 0x108E40). */
    lv = *((unsigned char *)&D_007474A0 + 0x5B1);
    if ((D_00569B70.data->flags & 0x4000000) || D_003C2F84->unk14 != 0)
        lv = D_005864F0.unk5B4;
    self->unk600 = 1.0f;
    switch (lv) {
    case 1:
        break;
    case 2:
        self->unk600 = 1.2f;
        break;
    case 3:
        self->unk600 = 1.4f;
        break;
    case 4:
        self->unk600 = 1.6f;
        break;
    case 5:
        self->unk600 = 1.8f;
        break;
    case 6:
        self->unk600 = 2.0f;
        break;
    case 7:
        self->unk600 = 2.2f;
        break;
    case 8:
        self->unk600 = 2.4f;
        break;
    }

    if (D_007474A0.padBtn & 0x80)
        self->unk621 = 3;
    if (D_007474A0.padBtn & 0x10)
        self->unk622 = 3;
    if (D_007474A0.padBtn & 0x20)
        self->unk625 = 3;
    if (D_007474A0.padBtn & 0x40)
        self->unk623 = 3;
    if (D_007474A0.padBtn & 0x8)
        self->unk624 = 3;
    if (D_007474A0.language == 0)
        btn = D_007474A0.padBtn & 0x40;
    else
        btn = D_007474A0.padBtn & 0x10;
    if (btn != 0)
        self->unk626 = 3;
    if (self->unk61D != 0 && self->unk608 < 1.0471976f) {
        if (self->unk628 != 0) {
            self->unk628 = 0;
            self->unk627 = 2;
        } else {
            self->unk628 = 10;
        }
    }
    cEm00_updateSlotCooldown(self);

    VU0_SQC2_VF0_MEM(&dir, 0);
    CVEC_SET_SUB(dir, &D_005CAFF0->target, &D_005CAFF0->eye);
    self->unk15F8 = capVu0Atan2(dir.x, dir.z);
    if (self->unk61F != 0)
        self->unk15FC = Adjust_theta(self->unk15F8 + self->unk604);
    printf_2E0D60(8, 0x10, 0x28, 0x118, 0, 0x19, D_0041B900, self->unk15F8);
    printf_2E0D60(8, 0x10, 0x28, 0x12C, 0, 0x19, D_0041B910, self->unk15FC);

    if (self->unk648 != 0)
        self->unk648--;
    if (self->unk1600 != 0)
        self->unk1600--;
    if (self->unk1601 != 0)
        self->unk1601--;
    if (self->unk1602 != 0)
        self->unk1602--;
    if (self->comboTimer != 0)
        self->comboTimer--;
    if (self->unk1618 != 0)
        self->unk1618--;
    if (self->unk1603 != 0)
        self->unk1603--;
    /* (char *): func_00124C30 takes the player as char * (pl00.h:124). */
    func_00124C30((char *)self, 0);

    if (self->unk690 != 0) {
        CVEC_COPY(ret_, self->base.pos);
        self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 26.0f, 0.61086524f,
                                     0, 0, 0);
        if (self->unk690 == 0) {
            CVEC_COPY(ret_, self->base.pos);
            self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 10.0f,
                                         3.1415927f, 0, 0, 0);
        }
    } else {
        CVEC_COPY(ret_, self->base.pos);
        self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 24.0f, 0.5235988f,
                                     0, 0, 0);
        if (self->unk690 == 0) {
            CVEC_COPY(ret_, self->base.pos);
            self->unk690 = func_00291010(&D_005864F0, &ret_, self->base.rot.y, 8.0f,
                                         3.1415927f, 0, 0, 0);
        }
    }
    self->unk15F0 = self->unk5D8 == 4 ? D_003BD46C : D_003BD468;
    func_00123460(self);
    func_00109928(self);
    self->unk15F4 &= 0xFE000076;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
    self->base.objFlags &= ~0x10000;
    DmgObj_stopDamageVolumes(self);
    self->unk1610 = 1.0f;

    /* The casts below are the g++ 2.x method call of src/cod/00102728.c:16-28: entry mode
     * of D_003BD0B8, a direct function or a method-table slot (0x109320..0x109384). */
    i8 = self->base.mode * 8;
    e = D_003BD0B8 + i8;
    type = *(short *)(e + 2);
    if (type >= 0) {
        int base = *(int *)((char *)self + *(short *)(e + 4));
        entry = *(long *)(base + type * 8 - 8);
        fp = (void (*)(void *))(int)(entry >> 32);
    } else {
        fp = *(void (**)(void *))(D_003BD0B8 + i8 + 4);
    }
    f0 = *(short *)(D_003BD0B8 + self->base.mode * 8);
    if (type >= 0)
        arg = (short)entry + f0;
    else
        arg = f0;
    fp((char *)self + arg);

    if (D_005CB000.mode != 0)
        self->base.hitFlash = 5.0f;
    if (self->unk678 != 0) {
        if (self->unk1603 != 0) {
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[0], 0);
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[1], 0);
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[2], 0);
        } else {
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[0], 1);
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[1], 1);
            cDamageUnit_SetDamageCollActive_1FD610(self->unk678, self->unk67C[2], 1);
        }
    }
    FxObj_updateStateEffect(self);
    func_001236E8(self);
    func_00123908(self);

    VU0_SQC2_VF0_MEM(&ret_, 0);
    CVEC_ASSIGN(ret_, self->base.pos);
    cCollisionSolidManage_ChkHit(&D_00462FC0, &self->base);
    flags = self->unk15F4;
    ok = flags & 0x1000;
    ok = ok == 0;
    if (flags & 0x2000)
        ok = 0;
    if (ok) {
        VU0_SQC2_VF0_MEM(&tmp_, 0);
        if (ChkCollScrWall(&self->base, 0.4f, &tmp_, (flags & 0x80) ? 0x224 : 0x200, &wall,
                           0, 0) != 0) {
            self->base.pos->x = tmp_.x;
            self->base.pos->z = tmp_.z;
        }
    }

    self->base.groundKind = 0;
    self->base.unk480.x = 0.0f;
    self->base.unk480.y = 1.0f;
    self->base.unk480.z = 0.0f;
    if (!(self->unk15F4 & 0x80)) {
        y = self->base.pos->y;
        VU0_SQC2_VF0_MEM(&tmp_, 0);
        if (func_001329C0(&self->base, &tmp_, &self->base.unk480, &ground, 20.0f) != 0) {
            y = tmp_.y;
            /* (unsigned short *): AK_HIT_INFO has no layout in the headers; retail reads its
             * first halfword (lhu at 0x109534). */
            self->base.groundKind = *(unsigned short *)ground;
        } else {
            self->base.unk480.y = 1.0f;
            self->base.unk480.x = 0.0f;
            self->base.unk480.z = 0.0f;
        }
        if (self->unk1608 == 0.0f) {
            if (self->base.pos->y < y + 0.4f) {
                self->base.pos->y = y;
                self->unk1608 = 0.0f;
            } else {
                self->unk1608 -= self->unk1604;
                self->base.pos->y += self->unk1608;
            }
        } else {
            self->unk1608 -= self->unk1604;
            self->base.pos->y += self->unk1608;
        }
        if (self->base.pos->y < y) {
            self->base.pos->y = y;
            self->unk1608 = 0.0f;
        }
    }

    cObjBase_SetSeqEffect(self);
    self->base.unk258 &= 0x7FFFFFFF;
    if ((self->base.seqFlags & 0x404) || (self->unk15F4 & 0x80))
        self->base.unk258 |= 0x80000000;
    self->base.unk258 &= 0xBFFFFFFF;
    if (self->unk15F4 & 0x40000)
        self->base.unk258 |= 0x40000000;

    /* (int *): retail stores the child count in tmp_'s first word (sw at 0x109668). */
    child = cGameObj_childAt(&self->base, (int *)&tmp_, 0);
    if (child != 0) {
        cVec_unitOf(&unit, &self->base.unk480);
        VU0_LQC2(4, &unit, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        CVEC_ASSIGN_VEC(self->base.unk480, tmp_);
        k = (1.0f - self->base.unk480.y) * 1.2f * 0.5f;
        if (k > 0.06f)
            k = 0.06f;
        if (self->base.seqFlags & 0xC)
            k = 0.0f;
        D_003BD470 = D_003BD470 * 0.85f + k * 0.15f;
        if (D_003BD470 < 0.0f)
            D_003BD470 = 0.0f;
        child->anchor->y -= D_003BD470;
    }
    /* (struct cModel *): cGameObj repeats cModel's fields (CMODEL_FIELDS, cModel.h:267). */
    cModel_calcParts((struct cModel *)self);
    IK_InverseKinematics(self->base.ik, self);
    cModel_calcWorldParts((struct cModel *)self);
    func_00123160(self);

    VU0_ZERO_VSUB_XYZ_MEM(&unit, 0, self->base.pos, &ret_);
    VU0_LQC2(4, &unit, 0);
    VU0_SQC2_MEM(4, &tmp_, 0);
    CVEC_ASSIGN_VEC(self->base.vel, tmp_);
    CVEC_ASSIGN_PP(self->unk630, &self->base.posA);
    CVEC_ASSIGN_PP(self->base.posA, self->base.pos);
    ClearLinkedTarget_12CC00(self);
    cCoreSave_updateVitalMax(&D_00569B70);
    self->base.hpMax = cCoreSave_getVitalMax(&D_00569B70);
    cCoreSave_setVital(&D_00569B70, self->base.hp);
    cHeatSys_UpdateHeatMax(&D_005CB000, 120.0f);
    if (self->sub698 != 0 || self->sub6A0 != 0)
    {
        cCockPrintData *g = &Cockpit->gold;

        g->mode |= 1;
    }
    costume = cCoreSave_getCostumeNo(&D_00569B70);
    if (costume < 6) {
        if (costume >= 4)
            self->unk674 = 0.0f;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_00108AB0);
#endif
