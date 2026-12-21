/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_00153158: the vector slots 0x00..0x5F are retail's. Retail also stores 1.0f to
 * sp+0x60 and sp+0x64 before each upper clamp (0x1532C0, 0x1532F4) and never reads them,
 * which makes its frame 0x130; this build has no such stores and a 0x120 frame. This build
 * also keeps %hi(D_00747A2C) in s8 across the calls, where retail loads it again at each
 * flag test (0x153468, 0x1534E8). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/gameWork.h"

/* No header declares these; the types are the definitions' (0015ada0.c:16, 00159fc8.c:81,
 * 001478a8.c:5, 0015a9a0.cc:51, 0012ce20.c:4). drawArrow (0x15FB98) is still asm: from in a0,
 * to in a1, the colour in a2 (0x153530..0x153560). */
extern float sqrtf(float x);
extern cVec *Quat_rotatePoint(cVec *dst, cVec *q, cVec *v);
extern void Quaternion_SetRotationAxis(cVec *q, cVec *axis, float angle);
extern void MtxInitRotQuaternion(float m[4][4], float q[4]);
extern void func_0015ABA0(cVec *q, cVec *xdir, cVec *dirZ);
extern int Circle_line2(char *a0, int x, float f1, int a2, int a3);
extern void drawArrow(cVec *from, cVec *to, unsigned int color);
extern cVec D_003BD8A0;

/* cParts names nothing inside unk158 (cModel.h:259): the bone length at 0x158 (read at
 * 0x153244 and 0x153248) and the rest rotation quaternion at 0x160 (0x153320). */
#define PARTS_LEN(p)  (*(float *)((char *)(p) + 0x158))
#define PARTS_QUAT(p) ((cVec *)((char *)(p) + 0x160))

static __inline__ float ik_min(const float &v, const float &hi)
{
    return v < hi ? v : hi;
}

/* *d = a * b, the Hamilton product (0x153564..0x153618). */
static __inline__ void quat_mul(cVec *d, cVec *a, cVec *b)
{
    d->x = a->y * b->z - a->z * b->y + a->x * b->w + a->w * b->x;
    d->y = a->z * b->x - a->x * b->z + a->y * b->w + a->w * b->y;
    d->z = a->x * b->y - a->y * b->x + a->z * b->w + a->w * b->z;
    d->w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
}

/* d = unit(*v), built in t: zero when the length is not positive (0x153360..0x1533C4). */
#define IK_UNIT(d, v, t)                                        \
    {                                                           \
        float n_;                                               \
                                                                \
        CVEC_ZERO(t);                                           \
        n_ = Tramp_001F7DF8_00101E28(v);                        \
        if (n_ > 0.0f) {                                        \
            float k_ = 1.0f / n_;                               \
                                                                \
            (t).w = (v)->w;                                     \
            (t).x = (v)->x * k_;                                \
            (t).y = (v)->y * k_;                                \
            (t).z = (v)->z * k_;                                \
        }                                                       \
        CVEC_COPY(d, &(t));                                     \
    }

/* Two-bone IK: turns a and its child b so the chain reaches c.
 * The distance a-c is stretched by the debug byte while bit 0 of D_00747A2C is set
 * (0x153200). The joint angles are left at 0 when c is out of reach (0x15325C); each
 * cosine is clamped to [-1, 1] before capVu0Acos (0x1532B4..0x153310). With bit 0 set,
 * the three joints get circles (0x153474) and the two axes arrows (0x1534F4). a's
 * position is saved before its matrix is rebuilt (0x153628) and put back after (0x1536E0). */
__attribute__((section(".text.func_00153158")))
void func_00153158(cParts *a, cParts *b, cParts *c)
{
    cVec d;
    float dist;
    float la, lb;
    float angA, angB;

    {
        cVec t;

        VU0_ZERO_VSUB_XYZ_MEM(&t, 0, a->pos, c->pos);
        VU0_LQC2(4, &t, 0);
        VU0_SQC2_MEM(4, &d, 0);
    }
    cVec q;
    cVec r;
    cVec z;
    CVEC_TEMPS;

    dist = __builtin_sqrtf(capVu0LengthSq(&d));
    {
        GameSys *sys = &D_00747A2C;

        /* GameWork 0xDF, which gameWork.h doesn't name; retail reaches it from
         * D_00747A2C's address (0x15320C, 0x153210). */
        if (sys->unk00 & 1)
            dist += -((float)((unsigned char *)sys)[-0x4AD] - 128.0f) * 0.0078125f * dist;
    }
    la = PARTS_LEN(a);
    lb = PARTS_LEN(b);
    angA = 0.0f;
    angB = 0.0f;
    if (dist < la + lb) {
        float cosA = (la * la + dist * dist - lb * lb) / (2.0f * la * dist);
        float cosB = (dist * dist + lb * lb - la * la) / (2.0f * dist * lb);

        if (cosA < -1.0f)
            cosA = -1.0f;
        angA = capVu0Acos(ik_min(cosA, 1.0f));
        if (cosB < -1.0f)
            cosB = -1.0f;
        angB = capVu0Acos(ik_min(cosB, 1.0f));
    }
    CVEC_COPY(q, &D_003BD8A0);
    Quat_rotatePoint(&d, PARTS_QUAT(a), &q);
    CVEC_ZERO(r);
    capVu0ApplyMatrixXYZ(&r, a->mtx, &d);
    IK_UNIT(z, &r, ret_);
    r.x = z.x;
    r.y = z.y;
    r.z = z.z;
    VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, b->pos, a->pos);
    VU0_LQC2(4, &tmp_, 0);
    VU0_SQC2_MEM(4, &ret_, 0);
    IK_UNIT(z, &ret_, tmp_);
    if (D_00747A2C.unk00 & 1) {
        /* Circle_line2 takes the position as char * (0012ce20.c:4). */
        Circle_line2((char *)a->pos, 0x808CE6F0, 0.2f, 1, 1);
        Circle_line2((char *)b->pos, 0x80998877, 0.2f, 1, 1);
        Circle_line2((char *)c->pos, 0x80FACE87, 0.2f, 1, 1);
    }
    func_0015ABA0(&q, &r, &z);
    if (D_00747A2C.unk00 & 1) {
        CVEC_ADD(a->pos, &r);
        drawArrow(a->pos, &ret_, 0x807FFF00);
        CVEC_ADD(a->pos, &z);
        drawArrow(a->pos, &ret_, 0x807FFF00);
    }
    quat_mul(&r, &q, PARTS_QUAT(a));
    q.x = r.x;
    q.y = r.y;
    q.z = r.z;
    q.w = r.w;
    Quaternion_SetRotationAxis(&r, &d, -angA);
    CVEC_COPY(z, a->pos);
    quat_mul(&ret_, &q, &r);
    /* MtxInitRotQuaternion takes float[4][4] (001478a8.c:5); cParts.mtx is float[16]
     * (cModel.h:243). */
    MtxInitRotQuaternion((float (*)[4])a->mtx, &ret_.x);
    CVEC_PUT(a->pos, z);
    Quaternion_SetRotationAxis(&r, &d, angB);
    quat_mul(&ret_, &q, &r);
    MtxInitRotQuaternion((float (*)[4])b->mtx, &ret_.x);
    sceVu0ApplyMatrix(b->pos, a->mtx, b->anchor);
}
#else
INCLUDE_ASM("asm/nonmatching", func_00153158);
#endif

}
