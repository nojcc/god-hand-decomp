/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cOl40.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern void MtxInitRotVec(void *mtx, cVec *rot, unsigned char order);
extern void MtxMulScaleVec(void *dst, void *src, cVec *scale);
extern void MtxCopy(void *dst, void *src);

typedef struct cPosRotVt {
    char unk00[0x80];
    short getPosDelta;                  /* 0x80 */
    short pad82;
    cVec *(*getPos)(void *self);        /* 0x84 */
    short getRotDelta;                  /* 0x88 */
    short pad8A;
    cVec *(*getRot)(void *self);        /* 0x8C */
} cPosRotVt;

extern void func_001B7EE0(void *self, float dist);
extern int GetField_54_173900(void *a0);

static __inline__ cVec *get_pos(void *obj)
{
    cPosRotVt *vt = (cPosRotVt *)((cObj *)obj)->vtable;
    return vt->getPos((char *)obj + vt->getPosDelta);
}

static __inline__ cVec *get_rot(void *obj)
{
    cPosRotVt *vt = (cPosRotVt *)((cObj *)obj)->vtable;
    return vt->getRot((char *)obj + vt->getRotDelta);
}

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

static __inline__ void vec_add_ip(cVec *dst, const cVec *rhs)
{
    VU0_VADD_XYZ_IP(dst, 0, rhs);
}

static __inline__ void debris_update(cOl40Debris *rec)
{
    if (GetField_54_173900(rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));

        vec_scale_to(&step, &rec->vel, rate);
        vec_add_ip(&rec->pos, &step);

        vec_scale_to(&step, &rec->spin, rate);
        vec_add_ip(&rec->rot, &step);

        Adjust_theta_vec(&rec->rot.x);
        {
            float mtx[16] __attribute__((aligned(16)));

            MtxInitRotVec(mtx, &rec->rot, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos.x);
            MtxMulScaleVec(mtx, mtx, &rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < -1000.0f) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Mode 0 of cOl40's phase table D_003BDB38, run by func_001841E8. While the
 * object stands: func_001846D8, the shake (func_00186398), then offer the
 * action (func_001B7EE0, 3.5) if the part on the player's side is still
 * there: part 1 within 45 degrees of rot.y, part 4 of rot.y + 90, part 3 of
 * rot.y - 90, part 2 otherwise. Then update the six parts while any is left, or break the
 * whole object (func_00185180) once all are dead, and move the debris. */
__attribute__((section(".text.cOl40_stepIdle")))
void cOl40_stepIdle(cOl40 *self)
{
    unsigned int i;

    if (cOl40_isDead(self) == 0) {
        float ang0;
        float ang1;
        float ang2;

        func_001846D8(self);
        func_00186398(self);

        ang0 = Adjust_theta(get_rot(self)->y + 0.0f);
        ang1 = Adjust_theta(get_rot(self)->y + 1.5707964f);
        ang2 = Adjust_theta(get_rot(self)->y + -1.5707964f);

        if (Dest_ck(&get_pos(self)->x, ang0, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->dead[1] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(&get_pos(self)->x, ang1, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->dead[4] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(&get_pos(self)->x, ang2, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->dead[3] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else {
            if (self->dead[2] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        }
    }

    if (self->dead[1] == 0 || self->dead[2] == 0 ||
        self->dead[3] == 0 || self->dead[4] == 0 ||
        self->dead[5] == 0 || self->dead[6] == 0) {
        func_00184A40(self);
        func_00184B60(self);
        func_00184CE0(self);
        func_00184E60(self);
        func_00184FE0(self);
        func_001850B0(self);
    } else {
        func_00185180(self);
    }

    for (i = 0; i < OL40_DEBRIS_NUM; i++) {
        debris_update(&self->debris[i]);
    }
}
