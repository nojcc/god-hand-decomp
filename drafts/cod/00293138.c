/* NON_MATCHING func_00293138 (sn-2.95.3-136, fp_hazard_rules fdiv): same length as retail.
 * Still differs: the scale of mate reads and writes 0($s2) where retail uses 0x40($sp)
 * (0x2935A4, 0x2935B4); after the copy of at into the first enemy (0x2935F4) this skips the
 * reload of unk560[0] on the path that copied nothing, and the byte stores that follow hold
 * the enemy in $v1 and 0x3B/0x3C in $v0, where retail has them the other way (0x293610 on). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/cVec.h"

#define EM_CATCH_NEAR_PHASE 0x3B /* the enemy sent to the spot (0x293614, 0x293678) */
#define EM_CATCH_FAR_PHASE  0x3C /* the other one (0x2936B4) */

/* unk560 holds cEmActor pointers; the two read here are cEm00s, as 002937c0.c:45 reads
 * specialEm. */
#define PAIR_EM(self, i) ((cEm00 *)(self)->unk560[i])

/* v.xyz *= s through a pointer: retail keeps &mate in $s2 from 0x29358C for the two
 * compares at 0x293630 and 0x293694, which CVEC_MUL_SCALAR on the name doesn't. */
static __inline__ void cVec_scaleXYZ(cVec *v, float s)
{
    VU0_VSCALE_XYZ_MEM(v, 0, s);
}

/* The frame from sp+0x30 (0x2931F8..0x293208, 0x2932D0, 0x29342C). r is the return slot of
 * the first two operators (0x2932E8, 0x293368), then the flat direction (0x2933C8); tmp is
 * the temporary, and the return slot of at - pos (0x2933F4); tmp2 is the temporary of
 * at - pos (0x2933D8) and the return slot of the last two (0x29350C, 0x293584). */
typedef struct PairFrame {
    cVec at;
    cVec mate;
    cVec from;
    cVec to;
    union {
        cVec ret;
        cVec dir;
    } r;
    cVec tmp;
    float rotY[16];
    cVec tmp2;
} PairFrame;

/* Sends the two enemies in unk560[0] and unk560[1] at the player together. Returns 0 when
 * either is missing (0x29316C, 0x293178), has hp <= 0 (0x293184, 0x293194), has mode set
 * (0x2931A0, 0x2931AC) or seqFlags & 0x90C (0x2931BC, 0x2931CC), when
 * cEmManage_CkPlCatched is true (0x2931E0), when D_005CB010 is set (0x2931F0), or when
 * ChkLine hits: from 0.5 above the player to (-2, 0.5, 15) in the player's frame (0x2932C0),
 * then from 0.5 above the spot out along the new heading (0x2934EC). The spot is 12 along
 * the first line (0x293388). irand picks which enemy goes to EM_CATCH_NEAR_PHASE there
 * (0x2935E4); the other goes to EM_CATCH_FAR_PHASE at spot + unit(spot) * 1.8
 * (0x293528..0x2935C4, 0x2936B4).
 * Then unk5A0..unk5A5 are cleared and it returns 1 (0x2936C8..0x2936E0). */
__attribute__((section(".text.func_00293138")))
int func_00293138(cEmManage *self)
{
    PairFrame f;
    cEm00 *em;
    float yaw;

    if (PAIR_EM(self, 0) == 0)
        return 0;
    if (PAIR_EM(self, 1) == 0)
        return 0;
    if (PAIR_EM(self, 0)->hp <= 0)
        return 0;
    if (PAIR_EM(self, 1)->hp <= 0)
        return 0;
    if (PAIR_EM(self, 0)->mode != 0)
        return 0;
    if (PAIR_EM(self, 1)->mode != 0)
        return 0;
    if (PAIR_EM(self, 0)->seqFlags & 0x90C)
        return 0;
    if (PAIR_EM(self, 1)->seqFlags & 0x90C)
        return 0;
    if (cEmManage_CkPlCatched(&D_005864F0))
        return 0;
    if (D_005CB010)
        return 0;

    cVec_zero(&f.at);
    cVec_zero(&f.mate);
    cVec_zero(&f.from);
    cVec_zero(&f.to);
    CVEC_ASSIGN(f.from, Getplayer()->pos);
    f.from.y += 0.5f;
    f.to.x = -2.0f;
    f.to.y = 0.5f;
    f.to.z = 15.0f;
    cVec_applyMatrix(&f.to, Getplayer()->mtx);
    if (ChkLine(&f.from, &f.to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1))
        return 0;

    /* at = to - from; */
    {
        cVec *a_ = &f.to;
        cVec *b_ = &f.from;
        cVec *t_ = &f.tmp;
        cVec *r_ = &f.r.ret;
        cVec *d_ = &f.at;

        VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, a_, b_);
        VU0_LQC2(4, t_, 0);
        VU0_SQC2_MEM(4, &f.r.ret, 0);
        if (d_ != r_) {
            d_->x = f.r.ret.x;
            d_->y = f.r.ret.y;
            d_->z = f.r.ret.z;
        }
    }
    /* at = unit(at); */
    {
        cVec *r_ = &f.r.ret;
        cVec *d_ = &f.at;

        cVec_unitOf(&f.tmp, &f.at);
        VU0_LQC2(4, &f.tmp, 0);
        VU0_SQC2_MEM(4, &f.r.ret, 0);
        if (d_ != r_) {
            d_->x = f.r.ret.x;
            d_->y = f.r.ret.y;
            d_->z = f.r.ret.z;
        }
    }
    CVEC_MUL_SCALAR(f.at, 12.0f);
    CVEC_ADD_TO(f.at, &f.from);
    f.at.y = Getplayer()->pos->y;

    /* dir = at - pos, flattened; the turn that faces along it. */
    cVec_zero(&f.r.dir);
    VU0_ZERO_VSUB_XYZ_MEM(&f.tmp2, 0, &f.at, Getplayer()->pos);
    VU0_LQC2(4, &f.tmp2, 0);
    VU0_SQC2_MEM(4, &f.tmp, 0);
    f.r.dir.x = f.tmp.x;
    f.r.dir.z = f.tmp.z;
    f.r.dir.y = 0.0f;
    yaw = Adjust_theta(capVu0Atan2(f.r.dir.x, f.r.dir.z) - 1.5707964f);
    MtxInitRotY(f.rotY, yaw);

    CVEC_ASSIGN(f.from, &f.at);
    f.from.y += 0.5f;
    f.to.x = 0.0f;
    f.to.y = 0.5f;
    f.to.z = PAIR_EM(self, 0)->scale.z * 1.8f + 2.0f;
    cVec_applyMatrix(&f.to, f.rotY);
    CVEC_ADD_TO(f.to, &f.at);
    if (ChkLine(&f.from, &f.to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1))
        return 0;

    /* mate = to - from, overwritten unread by mate = unit(at): retail stores both
     * (0x29351C..0x293524, 0x293598..0x2935A0). */
    VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &f.to, &f.from);
    VU0_LQC2(4, &f.tmp, 0);
    VU0_SQC2_MEM(4, &f.tmp2, 0);
    f.mate.x = f.tmp2.x;
    f.mate.y = f.tmp2.y;
    f.mate.z = f.tmp2.z;
    cVec_unitOf(&f.tmp, &f.at);
    VU0_LQC2(4, &f.tmp, 0);
    VU0_SQC2_MEM(4, &f.tmp2, 0);
    f.mate.x = f.tmp2.x;
    f.mate.y = f.tmp2.y;
    f.mate.z = f.tmp2.z;
    cVec_scaleXYZ(&f.mate, 1.8f);
    CVEC_ADD_TO(f.mate, &f.at);
    f.mate.y = Getplayer()->pos->y;

    if (irand() & 1) {
        cVec_copy3(&PAIR_EM(self, 0)->unk580, &f.at);
        em = PAIR_EM(self, 0);
        em->phase = EM_CATCH_NEAR_PHASE;
        em->mode = 0;
        em->step = 0;
        em->stepArg = 0;
        CVEC_ASSIGN_VEC(PAIR_EM(self, 1)->unk580, f.mate);
        em = PAIR_EM(self, 1);
        em->phase = EM_CATCH_FAR_PHASE;
        em->mode = 0;
        em->step = 0;
        em->stepArg = 0;
    } else {
        cVec_copy3(&PAIR_EM(self, 1)->unk580, &f.at);
        em = PAIR_EM(self, 1);
        em->phase = EM_CATCH_NEAR_PHASE;
        em->mode = 0;
        em->step = 0;
        em->stepArg = 0;
        CVEC_ASSIGN_VEC(PAIR_EM(self, 0)->unk580, f.mate);
        em = PAIR_EM(self, 0);
        em->phase = EM_CATCH_FAR_PHASE;
        em->mode = 0;
        em->step = 0;
        em->stepArg = 0;
    }
    self->unk5A3 = 0;
    self->unk5A4 = 0;
    self->unk5A5 = 0;
    self->unk5A0 = 0;
    self->unk5A1 = 0;
    self->unk5A2 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00293138);
#endif
