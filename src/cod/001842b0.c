/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

/* Declared in work's headers, not in main's. */
extern void MtxInitRotVec(void *mtx, cVec *rot, unsigned char order);
extern void MtxMulScaleVec(void *dst, void *src, cVec *scale);
extern void MtxCopy(void *dst, void *src);

typedef struct cOl40Debris {
    cVec pos;                           /* 0x00 */
    cVec rot;                           /* 0x10 */
    cVec vel;                           /* 0x20 */
    cVec spin;                          /* 0x30 */
    cVec scale;                         /* 0x40 */
    float *mtx;                         /* 0x50 */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 */
    char unk5C[4];
} cOl40Debris;                          /* 0x60 */

typedef struct cOl40 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x65C - 0x5E0];
    unsigned char partDead[6];          /* 0x65C..0x661 */
    char unk662[0x670 - 0x662];
    cOl40Debris debris[20];             /* 0x670..0xDF0 */
} cOl40;

typedef struct cPosRotVt {
    char unk00[0x80];
    short getPosDelta;                  /* 0x80 */
    short pad82;
    cVec *(*getPos)(void *self);        /* 0x84 */
    short getRotDelta;                  /* 0x88 */
    short pad8A;
    cVec *(*getRot)(void *self);        /* 0x8C */
} cPosRotVt;

extern unsigned char cOl40_isDead(cOl40 *self);
extern void func_001846D8(cOl40 *self);
extern void func_00186398(cOl40 *self);
extern void func_00184A40(cOl40 *self);
extern void func_00184B60(cOl40 *self);
extern void func_00184CE0(cOl40 *self);
extern void func_00184E60(cOl40 *self);
extern void func_00184FE0(cOl40 *self);
extern void func_001850B0(cOl40 *self);
extern void func_00185180(cOl40 *self);
extern void func_001B7EE0(void *self, float dist);
extern int Dest_ck(cVec *from, float cur, cVec *to, float max);
extern void CopyVec3ToField30_147C40(void *mtx, void *src);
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

        Adjust_theta_vec(&rec->rot);
        {
            float mtx[16] __attribute__((aligned(16)));

            MtxInitRotVec(mtx, &rec->rot, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos);
            MtxMulScaleVec(mtx, mtx, &rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < -1000.0f) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Per-frame update for cOl40: check which face the player is looking at to
 * offer interaction if intact, update the six destructible parts (or run
 * post-break logic when all six are broken), and step the 20 debris pieces. */
__attribute__((section(".text.func_001842B0")))
void func_001842B0(cOl40 *self)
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

        if (Dest_ck(get_pos(self), ang0, get_pos(Getplayer()), 0.7853982f) != 0) {
            if (self->partDead[0] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(get_pos(self), ang1, get_pos(Getplayer()), 0.7853982f) != 0) {
            if (self->partDead[3] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(get_pos(self), ang2, get_pos(Getplayer()), 0.7853982f) != 0) {
            if (self->partDead[2] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else {
            if (self->partDead[1] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        }
    }

    if (self->partDead[0] == 0 || self->partDead[1] == 0 ||
        self->partDead[2] == 0 || self->partDead[3] == 0 ||
        self->partDead[4] == 0 || self->partDead[5] == 0) {
        func_00184A40(self);
        func_00184B60(self);
        func_00184CE0(self);
        func_00184E60(self);
        func_00184FE0(self);
        func_001850B0(self);
    } else {
        func_00185180(self);
    }

    for (i = 0; i < 20; i++) {
        debris_update(&self->debris[i]);
    }
}
