/* NON_MATCHING func_001A70D8 (sn-2.95.3-136, fp_hazard_rules fdiv): same length as retail.
 * Still differs: this keeps &c (0x70) in a saved register across the two sceVu0ApplyMatrix
 * calls where retail rebuilds it after each (0x1A7370, 0x1A7520), so the frame is 0x130
 * with $s4 where retail's is 0x120 (0x1A70D8), and every saved register after it shifts;
 * ang and da sit in $f24/$f23 where retail has $f23/$f24 (0x1A73B4). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"

#define PARTS_OBJ_PART_NUM 32 /* loop bound, sltiu 0x20 at 0x1A76E8 */

/* File-local view of the object func_001A6F00 passes (0017b010.c:103); invMtx is the
 * inverse that func_001A6F00 builds (0017b010.c:97). */
typedef struct PartsObj {
    cOmBase base;
    char unk5E0[0x600 - 0x5E0];
    float invMtx[16];                   /* 0x600, read at 0x1A7130 */
    char unk640[0x6C4 - 0x640];
    float partZ[PARTS_OBJ_PART_NUM];    /* 0x6C4, written from [1] at 0x1A76D4 */
} PartsObj;

/* Retail's stack frame from 0x0 to 0xA0. Each union is one slot retail uses twice. */
typedef struct PartsFrame {
    cVec p;                             /* 0x00 */
    union {
        cVec ret;                       /* 0x10 the copy's result (0x1A7150) */
        cVec a;                         /* then the right end (0x1A7220) */
    } u10;
    union {
        cVec tmp;                       /* 0x20 the copy's temporary (0x1A713C) */
        cVec b;                         /* then the left end (0x1A73D4) */
    } u20;
    float m[4][4];                      /* 0x30 */
    cVec c;                             /* 0x70 */
    union {
        cVec ret;                       /* 0x80 the operators' results */
        int count;                      /* then childAtIdx's count (0x1A75A4) */
    } u80;
    union {
        cVec tmp;                       /* 0x90 the operators' temporaries */
        cVec n;                         /* and the unit vector (0x1A72C4) */
    } u90;
} PartsFrame;

/* Takes pos into the object's frame (p) and returns if r <= 0 (0x1A7128), if p.z is beyond
 * +-3r (0x1A7190, 0x1A71A4), p.x beyond +-(r + 8) (0x1A71C4, 0x1A71D8) or p.y above 3 or
 * below -1 (0x1A71EC, 0x1A7208). If p.x + r < 8 (0x1A7234), a is the point on the circle of
 * radius r round p where the line from (8, 0, 0) touches it, and da = |8 - p.x|; otherwise
 * a.x = p.x + 2r and da = 0 (0x1A73B0). The same for b from (-8, 0, 0) when
 * p.x - r > -8 (0x1A73E0), with db = |-8 - p.x|; otherwise b.x = p.x - 2r and db = b.y
 * (0x1A7560). Then for each child i from 1 to 31 at x = -7.5 + (i - 1) / 2 (0x1A757C,
 * 0x1A76D8) that exists (0x1A75CC): right of a.x (0x1A75DC) it raises the child's anchor z
 * to a.z * |8 - x| / da (0x1A762C) and records nothing; left of b.x (0x1A7644) to
 * b.z * |-8 - x| / db; otherwise to p.z + r * sin(acos((x - p.x) / r)) (0x1A769C). In those
 * two cases a raise also records the new z in partZ[i] (0x1A76C8 to 0x1A76D4). */
__attribute__((section(".text.func_001A70D8")))
void func_001A70D8(PartsObj *self, cVec *pos, float r)
{
    PartsFrame f;
    cOmBase *part;
    cVec *t_;
    float len;
    float ang;
    float da;
    float db;
    float inv;
    float z;
    float v;
    float d;
    float *pz;
    unsigned int i;

    cVec_zero(&f.p);
    if (r <= 0.0f)
        return;
    {
        cVec *a_ = pos;
        void *m_ = self->invMtx;
        cVec *r_;

        /* kept: retail holds &f.u20 in $s2 from 0x1A715C to the vsub at 0x1A73F0 */
        t_ = &f.u20.tmp;
        VU0_LQC2(4, a_, 0);
        VU0_SQC2_MEM(4, &f.u20.tmp, 0);
        sceVu0ApplyMatrix(t_, m_, t_);
        VU0_LQC2(4, t_, 0);
        VU0_SQC2_MEM(4, &f.u10.ret, 0);
        r_ = &f.u10.ret;
        if (&f.p != r_) {
            f.p.x = f.u10.ret.x;
            f.p.y = f.u10.ret.y;
            f.p.z = f.u10.ret.z;
        }
    }
    if (f.p.z > r * 3.0f || f.p.z < -(r * 3.0f))
        return;
    if (f.p.x > r + 8.0f || f.p.x < -(r + 8.0f))
        return;
    if (f.p.y > 3.0f || f.p.y < -1.0f)
        return;

    cVec_zero(&f.u10.a);
    cVec_zero(&f.u20.b);
    cVec_zero(&f.c);
    f.u10.a.x = 8.0f;
    f.u10.a.y = 0.0f;
    f.u10.a.z = 0.0f;
    if (f.p.x + r < 8.0f) {
        /* kept: retail holds &f.u90 in $s1 for the branch (0x1A723C) */
        cVec *n_ = &f.u90.tmp;

        VU0_ZERO_VSUB_XYZ_MEM(&f.u90.tmp, 0, &f.u10.a, &f.p);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.c.x = f.u80.ret.x;
        f.c.y = f.u80.ret.y;
        f.c.z = f.u80.ret.z;
        f.c.y = 0.0f;
        FPU_SQRT_S(len, f.c.x * f.c.x + f.c.z * f.c.z);
        ang = capVu0Acos(r / len);
        da = f.u10.a.x - f.p.x;
        da = absf(da);
        cVec_unitOf(&f.u90.n, &f.c);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.c.x = f.u80.ret.x;
        f.c.y = f.u80.ret.y;
        f.c.z = f.u80.ret.z;
        VU0_VSCALE_XYZ_MEM(&f.c, 0, r);
        MtxInitRotY(&f.m[0][0], -ang);
        sceVu0ApplyMatrix(&f.c, f.m, &f.c);
        VU0_LQC2(4, &f.c, 0);
        VU0_SQC2_MEM(4, &f.u90.tmp, 0);
        VU0_VADD_XYZ_IP(&f.u90.tmp, 0, &f.p);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.u10.a.x = f.u80.ret.x;
        f.u10.a.y = f.u80.ret.y;
        f.u10.a.z = f.u80.ret.z;
    } else {
        da = 0.0f;
        f.u10.a.x = f.p.x + (r + r);
    }

    f.u20.b.x = -8.0f;
    f.u20.b.y = 0.0f;
    f.u20.b.z = 0.0f;
    if (f.p.x - r > -8.0f) {
        /* kept: as in the branch above (0x1A73E8) */
        cVec *n_ = &f.u90.tmp;

        VU0_ZERO_VSUB_XYZ_MEM(&f.u90.tmp, 0, t_, &f.p);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.c.x = f.u80.ret.x;
        f.c.y = f.u80.ret.y;
        f.c.z = f.u80.ret.z;
        f.c.y = 0.0f;
        FPU_SQRT_S(len, f.c.x * f.c.x + f.c.z * f.c.z);
        ang = capVu0Acos(r / len);
        db = f.u20.b.x - f.p.x;
        db = absf(db);
        cVec_unitOf(&f.u90.n, &f.c);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.c.x = f.u80.ret.x;
        f.c.y = f.u80.ret.y;
        f.c.z = f.u80.ret.z;
        VU0_VSCALE_XYZ_MEM(&f.c, 0, r);
        MtxInitRotY(&f.m[0][0], ang);
        sceVu0ApplyMatrix(&f.c, f.m, &f.c);
        VU0_LQC2(4, &f.c, 0);
        VU0_SQC2_MEM(4, &f.u90.tmp, 0);
        VU0_VADD_XYZ_IP(&f.u90.tmp, 0, &f.p);
        VU0_LQC2(4, n_, 0);
        VU0_SQC2_MEM(4, &f.u80.ret, 0);
        f.u20.b.x = f.u80.ret.x;
        f.u20.b.y = f.u80.ret.y;
        f.u20.b.z = f.u80.ret.z;
    } else {
        db = f.u20.b.y;
        f.u20.b.x = f.p.x - (r + r);
    }

    inv = 1.0f / r;
    z = -7.5f;
    pz = &self->partZ[1];
    for (i = 1; i < PARTS_OBJ_PART_NUM; i++) {
        /* retail stores the count at 0x1A75A4 and never reads it */
        part = cOmBase_childAtIdx(&self->base, &f.u80.count, i);
        if (part != 0) {
            if (f.u10.a.x < z) {
                d = 8.0f - z;
                v = f.u10.a.z * absf(d) / da;
                if (part->anchor->z < v)
                    part->anchor->z = v;
            } else {
                if (z < f.u20.b.x) {
                    d = -8.0f - z;
                    v = f.u20.b.z * absf(d) / db;
                } else {
                    v = capVu0Sin(capVu0Acos((z - f.p.x) * inv)) * r + f.p.z;
                }
                if (part->anchor->z < v) {
                    part->anchor->z = v;
                    *pz = part->anchor->z;
                }
            }
        }
        z += 0.5f;
        pz++;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001A70D8);
#endif
