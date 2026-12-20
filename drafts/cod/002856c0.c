/* sn-2.95.3-136. NON_MATCHING
 *
 * func_002856C0: 357 for 358 instructions. Retail loads self->base.pos into v1 for the closing
 * subtraction (0x285BCC) and takes &v in v0, so its branches at 0x285B54 and 0x285BBC carry that
 * load in their delay slots; this build swaps the two registers and leaves the slot of the
 * last branch empty. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEma2.h"
#include "godhand/cObjBase.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/capVu0.h"
#include "godhand/emPhaseTable.h"
#include "godhand/cVecType.h"

extern void cObjBase_SetSeqEffect(cObjBase *a0);
extern void func_00285C58(cEma2 *self);
extern void func_002890A0(cEma2 *self);
extern EmPhaseTable D_003C03E0;        /* cEma2's per-mode handlers, three entries */

/* cEmBase words cEma2.h leaves as padding (cEma2.h:49); cEm00.h:242 and :247 name them. */
#define EMA2_PLAYER_DIST(s) (*(float *)((char *)(s) + 0x618))
#define EMA2_UNK623(s)      (*((unsigned char *)(s) + 0x623))

/* Alpha down by 0.1 from at most 1.0, see-through (0x2858F0..0x285938); at 0.15 or below, alpha
 * 0 and CMODEL_F_SHOWN instead of see-through (0x285944..0x2859E0). */
static __inline__ void cEma2_fadeOut(cEma2 *self)
{
    if (self->base.tint.w > 1.0f)
        self->base.tint.w = 1.0f;
    self->base.tint.w -= 0.1f;
    self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
    if (self->base.tint.w <= 0.15f) {
        self->base.tint.w = 0.0f;
        self->base.objFlags |= CMODEL_F_SHOWN;
        self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    }
}

/* Alpha up by 0.1, see-through until it reaches 1.0 (0x2859A0..0x2859EC). */
static __inline__ void cEma2_fadeIn(cEma2 *self)
{
    self->base.tint.w += 0.1f;
    if (self->base.tint.w >= 1.0f) {
        self->base.tint.w = 1.0f;
        self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
    } else {
        self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
    }
}

/* cEma2's per-frame update, slot 0x448CF4 of its table D_00448CA0 (00285c58.c:17). Nothing while
 * GAMEFLAG_FREEZE is set (0x2856EC). It stores the player distance (0x28570C), runs the hit
 * reaction func_00285C58 (0x285710), clears flags 0x10022 (0x285730) and turns its collision on
 * (0x285734). unk15BC and unk15C0 count down by speedRate while above 0 (0x28573C..0x285780);
 * a target from func_00291010 within 10 units and pi of its facing sets unk15C0 to 150
 * (0x2857BC, 0x2857D8). It clears unk258 bit 31 (0x2857F8), runs the handler for its mode from
 * D_003C03E0 (0x28586C) and clears CMODEL_F_SHOWN (0x285884). Unless mode and phase are both
 * 0x20 (0x28589C), alpha fades out while the squared ground distance to the player is over 900,
 * flags bit 0 and unk1604 are set and flags bit 0x10 is clear (0x2858A4..0x2858E0), and fades
 * in otherwise; flags bit 0x10 puts alpha back to 1.0 (0x2859F0). unk623 sets CMODEL_F_SHOWN
 * (0x285A20). On the same far test (0x285A60..0x285A90) its collision goes off (0x285AA8);
 * otherwise it builds its parts and IK (0x285AB8..0x285AD4), runs func_002890A0 (0x285ADC) and
 * checks hits (0x285AE8), and unless flags 0x30 is set (0x285AF0) it is pushed out of walls
 * (0x285B24) and, unless flags 0x10000 is set (0x285B48), its fall speed unk15B8 grows by
 * unk15B4 and it falls no lower than the floor func_001329C0 finds (0x285B7C..0x285BC8). vel is
 * set to pos minus pos before the wall and floor checks (0x285BCC..0x285C00), and posA to pos
 * (0x285C24). */
__attribute__((section(".text.func_002856C0")))
void func_002856C0(cEma2 *self)
{
    cVec prev;
    cVec d;
    cVec v;
    struct AK_HIT_INFO *info;
    struct AK_HIT_INFO *info2;
    float floorY;

    if (D_00747A78 & GAMEFLAG_FREEZE)
        return;
    EMA2_PLAYER_DIST(self) = capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &self->base.pos->x);
    func_00285C58(self);
    self->flags &= ~(EMA2_F_SELF_HIT | 0x20 | 0x10000);
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 1);
    if (self->unk15BC > 0.0f)
        self->unk15BC -= self->base.speedRate;
    if (self->unk15C0 > 0.0f)
        self->unk15C0 -= self->base.speedRate;
    VU0_LQC2(4, self->base.pos, 0);
    VU0_SQC2_MEM(4, &prev, 0);
    if (func_00291010(&D_005864F0, &prev, self->base.rot.y, 10.0f, 3.14159274f, 0, 1, 0) != 0)
        self->unk15C0 = 150.0f;
    self->base.unk258 &= 0x7FFFFFFF;
    EM_PHASE_RUN(&D_003C03E0, self, self->base.mode);
    self->base.objFlags &= 0xFFFFFFFD; /* ~CMODEL_F_SHOWN: 356 for 358 */
    /* (long *): retail reads mode and phase with one ld of 0x2F0..0x2F7 (0x285880) */
    if ((*(long *)&self->base.unk2F0 & 0xFFFF00000000) != 0x202000000000) {
        if (EMA2_PLAYER_DIST(self) > 900.0f && (self->flags & 1) && self->unk1604 != 0 &&
            !(self->flags & 0x10)) {
            /* retail tests the distance again here (0x2858E8), with its own fade-in (0x285958);
             * without the test: 338 for 358 */
            if (EMA2_PLAYER_DIST(self) > 900.0f)
                cEma2_fadeOut(self);
            else
                cEma2_fadeIn(self);
        } else {
            cEma2_fadeIn(self);
        }
        if (self->flags & 0x10) {
            self->base.tint.w = 1.0f;
            self->base.objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
    }
    if (EMA2_UNK623(self) != 0)
        self->base.objFlags |= CMODEL_F_SHOWN;
    VU0_SQC2_VF0(&prev, 0);
    cVec_copy3(&prev, self->base.pos);
    if (EMA2_PLAYER_DIST(self) > 900.0f && (self->flags & 1) && self->unk1604 != 0 &&
            !(self->flags & 0x10)) {
        cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    } else {
        /* (cObjBase *), (cModel *): cGameObj starts with cObjBase's fields (cGameObj.h:100),
         * which start with cModel's (cObjBase.h:102, cObj.h:33) */
        cObjBase_SetSeqEffect((cObjBase *)self);
        cModel_calcParts((cModel *)self);
        IK_InverseKinematics(self->base.ik, self);
        cModel_calcWorldParts((cModel *)self);
        func_002890A0(self);
        cCollisionSolidManage_ChkHit(&D_00462FC0, &self->base);
        if (!(self->flags & 0x30)) {
            VU0_SQC2_VF0_MEM(&d, 0);
            if (ChkCollScrWall(&self->base, 0.4f, &d, 0, &info, 0, 0) != 0) {
                self->base.pos->x = d.x;
                self->base.pos->z = d.z;
            }
            if (!(self->flags & 0x10000)) {
                floorY = self->base.pos->y;
                VU0_SQC2_VF0_MEM(&d, 0);
                if (func_001329C0(&self->base, &d, 0, &info2, 10.0f) != 0)
                    floorY = d.y;
                self->unk15B8 -= self->unk15B4;
                self->base.pos->y += self->unk15B8;
                if (self->base.pos->y < floorY) {
                    self->base.pos->y = floorY;
                    self->unk15B8 = 0.0f;
                }
            }
        }
    }
    VU0_ZERO_VSUB_XYZ_MEM(&v, 0, self->base.pos, &prev);
    VU0_LQC2(4, &v, 0);
    VU0_SQC2_MEM(4, &d, 0);
    cVec_copy3(&self->base.vel, &d);
    cVec_copy3(&self->base.posA, self->base.pos);
}
#else
INCLUDE_ASM("asm/nonmatching", func_002856C0);
#endif
