/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) so the per-case blocks share stack slots:
 * retail's frame is 0x160 (0x26BEF0); as C the same body needs 0x280.
 * Not matching yet: same size as retail (1796 words), 38 instructions differ. Retail computes
 * kind ^ 3 and kind ^ 2 before testing unk17C3 in case 2/3 (0x26C088..0x26C0C0); cases 6 and
 * 8 hold partNum in v0 for getPart(self, 4) where this build uses v1; cases 9 and 16 load
 * ret_ x, y, z in that order into f2, f1, f0; case 17 swaps v0 and v1 for &tmp_ and &pos. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cOmbe.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vecInline.h"

/* CreateObj kind of the thrown object (retail 0x26BF2C). */
#define EM_THROWN_KIND 0x3BE

/* Child i; (cOmBase *): cEm00 starts with cGameObj's fields like cOmBase
 * (cOmBase.h:37), the record cOmBase_childAt reads. */
static inline cOmBase *getPart(cEm00 *self, int i)
{
    int frame[3];

    return cOmBase_childAt((cOmBase *)self, frame, i);
}

/* Child i of partNum, or 0 (retail 0x26C0C4..0x26C0DC). */
static inline cOmBase *getPartIdx(cEm00 *self, int *frame, int i)
{
    int n;
    long in = 0;

    *frame = n = self->partNum;
    if (i > -1) {
        int below = i < n;

        in = below;
    }
    if (in & 0xFF)
        return self->children[i];
    return 0;
}

/* The held weapon's child 0 (retail 0x26C578). */
static inline cOmBase *getWeaponPart(cOmWeapon *w)
{
    int frame[3];

    return cOmBase_childAt(&w->base, frame, 0);
}

/* Throw object EM_THROWN_KIND from enemy self, its start point and velocity
 * set by kind (table D_00445640, retail 0x26BF8C), then hand it to
 * cOmbe_SetSpeed with a type (0x26DACC). Returns at once when CreateObj gives
 * 0 (0x26BF3C). Kinds:
 * 0 and default (0x26BFCC): forward 0.8 (1.2 at game level 5), type 0;
 * 1 (0x26C018): forward 0.1, type 1; 2 and 3 (0x26C068): from the hand part
 * (0xA or 0x10, swapped by unk17C3) toward the player, type 3; 4 (0x26C1E8):
 * low, type 4; 5 (0x26C268): from the hand toward the player, type 6..0xA by
 * emNo 0x270..0x274; 6 (0x26C410): from part 4, type 6..0xA by emNo; 7
 * (0x26C544): from weapon369's tip, side speed by arg, type 0xD; 8 (0x26C694):
 * from part 4 toward the player, type 0x12; 9 (0x26C7CC): from part 0x1F at
 * the player's head, type 0x13; 10, 11 (0x26C998, 0x26C9E0): types 0x14, 0x15;
 * 12 (0x26CA28): random spread on irand() & 3, type 0x16; 13 (0x26CAE0): low,
 * random, type 0x17; 14 (0x26CB8C): side offset by arg, type 0x18; 15
 * (0x26CC4C): type 0x19; 16 (0x26CC94): from weapon369's tip at a jittered
 * player point, type 0xC; 17 (0x26CE5C): toward the player, side speed by arg,
 * type 0xB; 18, 19 (0x26CF64, 0x26D014): low, random or by arg, type 0x17; 20
 * (0x26D12C): above self, type 2; 21 (0x26D1C8): from part 6 at a yaw by arg,
 * type 0x1D; 22, 23, 24 (0x26D358, 0x26D3D8, 0x26D42C): types 0x10, 0x1A,
 * 0x11; 25, 26 (0x26D4C8, 0x26D724): from between parts 9 and 0xE toward the
 * player at a yaw by arg, types 0x1F and 0x20; 27 (0x26D99C): sideways by arg,
 * type 0x1B or 0x1C. */
__attribute__((section(".text.func_0026BEF0")))
void func_0026BEF0(cEm00 *self, int kind, unsigned int arg)
{
    float mtx[16];
    cVec pos;
    cVec vel;
    cVec dir;
    cVec plPos;
    cVec rot;
    cGameObj *player;
    cGameObj *obj;
    cOmBase *part;
    int type;

    player = Getplayer();
    obj = CreateObj(EM_THROWN_KIND, 0xFFFF);
    if (obj == 0)
        return;
    cVec_zero(&pos);
    cVec_zero(&vel);
    cVec_zero(&dir);
    cVec_zero(&plPos);
    cVec_zero(&rot);
    cVec_copy3(&plPos, Getplayer()->pos);
    vel.x = 0.0f;
    vel.y = 0.0f;
    plPos.y += 1.3f;
    switch (kind) {
    case 0:
    default:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.2f;
        type = 0;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 1:
        type = 1;
        vel.z = 0.1f;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 1.2f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 2:
    case 3: {
        int frame[3];
        int i;

        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        i = 0xA;
        if (kind == 3)
            i = 0x10;
        if (self->unk17C3) {
            if (kind == 2)
                i = 0x10;
            if (kind == 3)
                i = 0xA;
        }
        part = getPartIdx(self, frame, i);
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 1.2f;
            cVec_applyMatrix(&pos, self->mtx);
        }
        {
            CVEC_TEMPS;
            cVec *a_ = Getplayer()->pos;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        type = 3;
        MtxInitRotY(mtx, Adjust_theta(Turn_dest_dir(self->rot.y, capVu0Atan2(dir.x, dir.z),
                                                    0.7853982f) + self->rot.y));
        cVec_applyMatrix(&vel, mtx);
        break;
    }
    case 4:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 4;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 5:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        {
            int frame[3];
            int i = 0xA;

            if (self->unk17C3)
                i = 0x10;
            part = getPartIdx(self, frame, i);
        }
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 1.2f;
            cVec_applyMatrix(&pos, self->mtx);
        }
        {
            CVEC_TEMPS;
            cVec *a_ = Getplayer()->pos;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        MtxInitRotY(mtx, Adjust_theta(Turn_dest_dir(self->rot.y, capVu0Atan2(dir.x, dir.z),
                                                    0.7853982f) + self->rot.y));
        cVec_applyMatrix(&vel, mtx);
        switch (self->emNo) {
        case 0x270:
        default:
            type = 6;
            break;
        case 0x271:
            type = 7;
            break;
        case 0x272:
            type = 8;
            break;
        case 0x273:
            type = 9;
            break;
        case 0x274:
            type = 0xA;
            break;
        }
        break;
    case 6:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        part = getPart(self, 4);
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 1.2f;
            cVec_applyMatrix(&pos, self->mtx);
        }
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        switch (self->emNo) {
        case 0x270:
        default:
            type = 6;
            break;
        case 0x271:
            type = 7;
            break;
        case 0x272:
            type = 8;
            break;
        case 0x273:
            type = 9;
            break;
        case 0x274:
            type = 0xA;
            break;
        }
        break;
    case 7: {
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        if (self->weapon369 != 0) {
            part = getWeaponPart(self->weapon369);
            if (part != 0) {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.8f;
                cVec_applyMatrix(&pos, part->mtx);
            }
        }
        vel.z = cCoreSave_getGameLevel(&D_00569B70) == 5 ? 1.0f : 0.8f;
        switch (arg) {
        case 0:
        default:
            vel.x = 0.0f;
            break;
        case 1:
            vel.x = 0.1f;
            break;
        case 2:
            vel.x = 0.2f;
            break;
        case 3:
            vel.x = -0.1f;
            break;
        case 4:
            vel.x = -0.2f;
            break;
        }
        type = 0xD;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        break;
    }
    case 8:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        part = getPart(self, 4);
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            pos.x = 0.0f;
            pos.y = 1.7f;
            pos.z = 0.0f;
            cVec_applyMatrix(&pos, self->mtx);
        }
        {
            CVEC_TEMPS;
            cVec *a_ = Getplayer()->pos;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        type = 0x12;
        MtxInitRotY(mtx, Adjust_theta(Turn_dest_dir(self->rot.y, capVu0Atan2(dir.x, dir.z),
                                                    0.7853982f) + self->rot.y));
        cVec_applyMatrix(&vel, mtx);
        break;
    case 9: {
        part = getPart(self, 0x1F);
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            pos.x = 0.0f;
            pos.y = 0.5f;
            pos.z = 0.0f;
            cVec_applyMatrix(&pos, self->mtx);
        }
        cVec_copy3(&dir, Getplayer()->pos);
        dir.y += 1.6f;
        {
            CVEC_TEMPS;
            cVec *a_ = &dir;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
            cVec_unitOf(&tmp_, &dir);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            vel.x = ret_.x;
            vel.y = ret_.y;
            vel.z = ret_.z;
        }
        CVEC_MUL_SCALAR(vel, cCoreSave_getGameLevel(&D_00569B70) == 5 ? 0.8f : 0.5f);
        type = 0x13;
        break;
    }
    case 10:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x14;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 11:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x15;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 12:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        vel.z += fRand1_1() * 0.1f;
        if (irand() & 3) {
            vel.x = fRand1_1() * 0.3f;
            vel.y = fRand1_1() * 0.01f;
        }
        type = 0x16;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 13:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x17;
        vel.z += fRand1_1() * 0.1f;
        vel.x = fRand1_1() * 0.1f;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 14:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.3f;
        pos.z = 0.3f;
        switch (arg) {
        case 0:
        default:
            pos.x = 0.0f;
            break;
        case 1:
            pos.x = 1.0f;
            break;
        case 2:
            pos.x = -1.0f;
            break;
        }
        type = 0x18;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 15:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        type = 0x19;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 16: {
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        if (self->weapon369 != 0) {
            part = getWeaponPart(self->weapon369);
            if (part != 0) {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.8f;
                cVec_applyMatrix(&pos, part->mtx);
            }
        }
        plPos.x += fRand1_1();
        plPos.y += fRand1_1();
        plPos.z += fRand1_1();
        {
            CVEC_TEMPS;
            cVec *a_ = &plPos;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
            cVec_unitOf(&tmp_, &dir);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            vel.x = ret_.x;
            vel.y = ret_.y;
            vel.z = ret_.z;
        }
        CVEC_MUL_SCALAR(vel, cCoreSave_getGameLevel(&D_00569B70) == 5 ? 0.5f : 0.3f);
        type = 0xC;
        break;
    }
    case 17:
        vel.z = 0.2f;
        switch (arg) {
        case 0:
            break;
        case 1:
            vel.x = 0.1f;
            break;
        case 2:
            vel.x = -0.1f;
            break;
        }
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        {
            CVEC_TEMPS;
            cVec *a_ = &plPos;
            cVec *b_ = &pos;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        type = 0xB;
        MtxInitRotY(mtx, Adjust_theta(Turn_dest_dir(self->rot.y, capVu0Atan2(dir.x, dir.z),
                                                    0.7853982f) + self->rot.y));
        cVec_applyMatrix(&vel, mtx);
        break;
    case 18:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x17;
        vel.z += fRand1_1() * 0.1f;
        vel.x = fRand1_1() * 0.3f;
        fRand1_1();
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 19:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        vel.z += fRand1_1() * 0.1f;
        switch (arg) {
        case 0:
            break;
        case 1:
            vel.x = 0.3f;
            break;
        case 2:
            vel.x = -0.3f;
            break;
        case 3:
            vel.x = 0.15f;
            break;
        case 4:
            vel.x = -0.15f;
            break;
        }
        type = 0x17;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 20:
        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        cVec_copy3(&pos, self->pos);
        type = 2;
        pos.y += 1.5f;
        break;
    case 21:
        rot.z = 0.0f;
        rot.x = 0.43633232f;
        switch (arg) {
        case 0:
        default:
            rot.y = -0.7853982f;
            break;
        case 1:
            rot.y = -0.47123888f;
            break;
        case 2:
            rot.y = -0.15707964f;
            break;
        case 3:
            rot.y = 0.15707964f;
            break;
        case 4:
            rot.y = 0.47123888f;
            break;
        case 5:
            rot.y = 0.7853982f;
            break;
        }
        rot.y += self->rot.y;
        rot.y = Adjust_theta(rot.y);
        MtxInitRotVec(mtx, &rot.x, 0);
        vel.z = 0.5f;
        cVec_applyMatrix(&vel, mtx);
        part = getPart(self, 6);
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        } else {
            cVec_copy3(&pos, self->pos);
            pos.y += 2.0f;
        }
        type = 0x1D;
        break;
    case 22:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x10;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 0.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 23:
        type = 0x1A;
        vel.z = 0.3f;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 24:
        vel.z = 0.5f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 0.8f;
        type = 0x11;
        MtxInitRotY(mtx, self->rot.y);
        cVec_applyMatrix(&vel, mtx);
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        cVec_applyMatrix(&pos, self->mtx);
        break;
    case 25: {
        cOmBase *a;
        cOmBase *b;
        float yaw;

        vel.z = 1.2f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.5f;
        cVec_copy3(&pos, self->pos);
        pos.y = player->pos->y;
        a = getPart(self, 9);
        b = getPart(self, 0xE);
        if (a != 0 && b != 0) {
            cVec mid;
            cVec sum;
            cVec tmp_;
            cVec *t_ = &tmp_;

            {
                cVec *a_ = a->pos;
                cVec *b_ = b->pos;

                VU0_LQC2(4, a_, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                VU0_VADD_XYZ_IP(&tmp_, 0, b_);
                VU0_LQC2(4, t_, 0);
                VU0_SQC2_MEM(4, &sum, 0);
            }
            {
                float f_ = 0.5f;

                VU0_LQC2(4, &sum, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                CVEC_MUL_SCALAR(tmp_, f_);
            }
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &mid, 0);
            pos.x = mid.x;
            pos.y = mid.y;
            pos.z = mid.z;
            pos.y = player->pos->y;
        }
        pos.y += 0.3f;
        {
            CVEC_TEMPS;
            CVEC_SUB(&plPos, &pos);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        yaw = capVu0Atan2(dir.x, dir.z);
        switch (arg) {
        case 0:
        default:
            yaw += 0.0f;
            break;
        case 1:
            yaw += 0.08726646f;
            break;
        case 2:
            yaw += 0.17453292f;
            break;
        case 3:
            yaw += 0.2617994f;
            break;
        case 4:
            yaw += 0.0f;
            break;
        case 5:
            yaw += -0.08726646f;
            break;
        case 6:
            yaw += -0.17453292f;
            break;
        case 7:
            yaw += -0.2617994f;
            break;
        }
        type = 0x1F;
        MtxInitRotY(mtx, yaw);
        cVec_applyMatrix(&vel, mtx);
        break;
    }
    case 26: {
        cOmBase *a;
        cOmBase *b;
        float yaw;

        vel.z = 0.8f;
        if (cCoreSave_getGameLevel(&D_00569B70) == 5)
            vel.z = 1.0f;
        cVec_copy3(&pos, self->pos);
        pos.y = player->pos->y;
        a = getPart(self, 9);
        b = getPart(self, 0xE);
        if (a != 0 && b != 0) {
            cVec mid;
            cVec sum;
            cVec tmp_;
            cVec *t_ = &tmp_;

            {
                cVec *a_ = a->pos;
                cVec *b_ = b->pos;

                VU0_LQC2(4, a_, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                VU0_VADD_XYZ_IP(&tmp_, 0, b_);
                VU0_LQC2(4, t_, 0);
                VU0_SQC2_MEM(4, &sum, 0);
            }
            {
                float f_ = 0.5f;

                VU0_LQC2(4, &sum, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                CVEC_MUL_SCALAR(tmp_, f_);
            }
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &mid, 0);
            pos.x = mid.x;
            pos.y = mid.y;
            pos.z = mid.z;
            pos.y = player->pos->y;
        }
        pos.y += 1.5f;
        {
            CVEC_TEMPS;
            CVEC_SUB(&plPos, &pos);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
        }
        yaw = capVu0Atan2(dir.x, dir.z);
        switch (arg) {
        case 0:
        default:
            yaw += 0.0f;
            break;
        case 1:
            yaw += 0.17453292f;
            break;
        case 2:
            yaw += 0.34906584f;
            break;
        case 3:
            yaw += 0.5235988f;
            break;
        case 4:
            yaw += 0.0f;
            break;
        case 5:
            yaw += -0.17453292f;
            break;
        case 6:
            yaw += -0.34906584f;
            break;
        case 7:
            yaw += -0.5235988f;
            break;
        }
        yaw = Adjust_theta(yaw);
        type = 0x20;
        MtxInitRotY(mtx, yaw);
        cVec_applyMatrix(&vel, mtx);
        break;
    }
    case 27: {
        float yaw;

        yaw = self->rot.y;
        if (arg != 0)
            yaw += 0.17453292f;
        else
            yaw -= 0.17453292f;
        yaw = Adjust_theta(yaw);
        vel.z = 0.3f;
        MtxInitRotY(mtx, yaw);
        cVec_applyMatrix(&vel, mtx);
        pos.z = 0.3f;
        pos.y = 1.3f;
        pos.x = 0.0f;
        pos.x = arg != 0 ? 1.0f : -1.0f;
        cVec_applyMatrix(&pos, self->mtx);
        type = arg != 0 ? 0x1B : 0x1C;
        break;
    }
    }
    /* (char *): initialDelta is a byte offset. */
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns cGameObj *, and kind EM_THROWN_KIND is a cOmbe;
     * (cGameObj *): cEm00 starts with cGameObj's fields (cEm00.h:1-5). */
    cOmbe_SetSpeed((cOmbe *)obj, (cGameObj *)self, &vel, type);
}

#else
INCLUDE_ASM("asm/nonmatching", func_0026BEF0);
#endif

}
