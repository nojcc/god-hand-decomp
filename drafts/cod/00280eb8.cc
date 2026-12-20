/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_00280EB8: 232 words vs retail 233; the frame (0x110) and its slots are retail's. This
 * build keeps the 0.0f of cVec_unitOf's length test in f20 from before the length call to the
 * three rot stores, which adds the f20 save and restore; retail loads it after the call
 * (0x281108) and stores rot with sw $zero (0x28121C, 0x281220, 0x28122C). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/player.h"
#include "godhand/cOmbe.h"
#include "godhand/cCoreSave.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"
#include "godhand/cVec.h"

#define PL_THROWN_KIND 0x3BE            /* CreateObj kind of the thrown object (cOmbe) */

/* Throw a cOmbe (kind 0x3BE, 0x280EE0) at the player; returns at once when CreateObj fails.
 * The target is the player's position 1.3 higher. When self has a child 0, the target moves 0.4
 * to the side of the child-0-to-target line, to the left or right by `side` (0x280F78..0x281018).
 * The start is child 5 (side set) or child 4 when that child exists, else 0.3 ahead and 1.3 up in
 * self's frame (0x281028..0x2810C0). The speed is the unit start-to-target vector times 1.7 at
 * game level 5, else 1.5 (0x281180..0x2811B8). arg1 is not read: a1 is set to 0xFFFF at
 * 0x280EBC before any use. */
__attribute__((section(".text.func_00280EB8")))
void func_00280EB8(cGameObj *self, int arg1, int side)
{
    cVec pos;
    cVec speed;
    cVec off;
    cVec dst;
    cGameObj *obj;
    cOmBase *part;

    obj = CreateObj(PL_THROWN_KIND, 0xFFFF);
    if (obj == 0)
        return;
    cVec_zero(&pos);
    cVec_zero(&speed);
    cVec_zero(&off);
    cVec_zero(&dst);
    cVec_copy3(&dst, Getplayer()->pos);
    dst.y += 1.3f;
    speed.x = 0.0f;
    speed.y = 0.0f;
    {
        int frame[3];
        cOmBase *root = cGameObj_childAt(self, frame, 0);

        if (root != 0) {
            float mtx[16];
            CVEC_TEMPS;

            CVEC_SUB(&dst, root->pos);
            /* Copied with no self-check (0x280F9C..0x280FBC), so not operator=. */
            off.x = ret_.x;
            off.y = ret_.y;
            off.z = ret_.z;
            MtxInitRotY(mtx, capVu0Atan2(off.x, off.z));
            off.y = 0.0f;
            off.x = side ? -0.4f : 0.4f;
            off.z = 0.0f;
            cVec_applyMatrix(&off, mtx);
            CVEC_ADD_TO(dst, &off);
        }
    }
    pos.x = 0.0f;
    pos.y = 1.3f;
    pos.z = 0.3f;
    cVec_applyMatrix(&pos, self->mtx);
    {
        int frame[3];

        if (side)
            part = cGameObj_childAt(self, frame, 5);
        else
            part = cGameObj_childAt(self, frame, 4);
    }
    if (part != 0)
        cVec_copy3(&pos, part->pos);
    {
        CVEC_TEMPS;

        CVEC_SUB(&dst, &pos);
        /* Both copies have no self-check (0x2810E0..0x2810F4, 0x281164..0x281184). */
        off.x = ret_.x;
        off.y = ret_.y;
        off.z = ret_.z;
        cVec_unitOf(&tmp_, &off);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        speed.x = ret_.x;
        speed.y = ret_.y;
        speed.z = ret_.z;
    }
    CVEC_MUL_SCALAR(speed, cCoreSave_getGameLevel(&D_00569B70) == 5 ? 1.7f : 1.5f);
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns cGameObj *, and kind PL_THROWN_KIND is a cOmbe */
    cOmbe_SetSpeed((cOmbe *)obj, self, &speed, 0x1E);
}
#else
INCLUDE_ASM("asm/nonmatching", func_00280EB8);
#endif

}
