/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules sqrt,fdiv, extern_jtbl D_0041EDC0.
 * NON_MATCHING
 *
 * func_00152448: 373 for 374 instructions. Still differs from retail:
 * - retail's assembler padded the table search loop with a nop at 0x1525AC (the R5900
 *   short-loop pad in a loop with an inner branch); ee-as doesn't pad it, and sn-cc-wrap's
 *   --call-loop-pad covers only single-block call loops (scripts/sn-cc-wrap.py:947);
 * - register choice: the switch index (v1 at 0x152690), the reload of the spilled
 *   &p->invPos (0x152870) and the &f.pt argument (a2 at 0x152944).
 */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/libm.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* One link record of the motion: the part and the axis its chain turns about. */
typedef struct IkLink {
    signed char part;                   /* 0x0 0x7F ends the table (0x15257C) */
    char unk1[3];
    unsigned char axis;                 /* 0x4 1..6, 0 for none (0x1525B8) */
    char unk5[7];
} IkLink;

/* The motion setMotionInfo passes (cObjBase.motion, cObjBase.h:118); links start at 8
 * (0x152454) and step by 0xC (0x152598). */
typedef struct IkMotion {
    char unk0[8];
    IkLink link[1];                     /* 0x8 */
} IkMotion;

/* cParts words inside unk158 (cModel.h:255) that this function writes. */
#define PARTS_LEN(p)  (*(float *)((char *)(p) + 0x158))   /* link length, 0x15267C */
#define PARTS_QUAT(p) ((float *)((char *)(p) + 0x160))    /* inverse turn, 0x152988 */
#define PARTS_TIP(p)  ((cVec *)((char *)(p) + 0x1A0))     /* turned point, 0x1529C4 */

/* The frame in retail's stack order: the lookups' dead count at 0 (0x1524CC), then the
 * vectors; up is also the first difference's temporary (0x152608), q the second's
 * (0x1527F0) and t the third's (0x15286C). */
typedef struct IkFrame {
    int count;
    char unk04[0xC];
    cVec v;                             /* 0x10 */
    cVec up;                            /* 0x20 */
    cVec dir;                           /* 0x30 */
    cVec q;                             /* 0x40 */
    cVec t;                             /* 0x50 */
    cVec pt;                            /* 0x60 */
} IkFrame;

extern char D_003BD8A0[];
extern void func_001507B8(float *a0, float *a1, float *a2);
extern void Quaternion_SetCoordinateRotationZ(cVec *q, cVec *dirZ, cVec *up);
extern cVec *Quat_rotatePoint(cVec *dst, cVec *q, cVec *v);

/* frame takes the dead count store; the const int & range test gives retail's flag at
 * 0x1524C0..0x1524D8 (001775c0.cc:39 has the same helper). */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* setMotionInfo's call (0x157BCC) with &obj->ik, obj and obj->motion. Sets *ik to 1.0,
 * clears CMODEL_F_NEAR, and clears the link bits and length of every part
 * (0x1524C0..0x152514). Then for each part (0x152530) it finds the part's link record,
 * stopping at the 0x7F end (0x152584..0x1525B0); it skips the part when the record's axis
 * is 0, or the part, its next or the one after is missing (0x1525BC..0x1525D4).
 * Otherwise it sets CMODEL_F_NEAR and the link bits, stores both link lengths scaled by
 * the object's scale (0x15267C, 0x15285C), picks the up axis from the record (0x1526B0),
 * marks links that lie along one axis (0x15272C), and stores the inverse of the turn from
 * the chain's direction to up and the point it turns (0x1529B8). */
__attribute__((section(".text.func_00152448")))
void func_00152448(float *ik, cOmBase *self, IkMotion *motion)
{
    IkFrame f;
    IkLink *links = motion->link;
    int i;
    int j;

    *ik = 1.0f;
    self->objFlags &= 0xFFFFFFDF;       /* ~CMODEL_F_NEAR: addiu -33, retail lui/ori 0x152468 */
    for (i = 0; i < self->partNum; i++) {
        cOmBase *c = childAtRange(self, &f.count, i, 0);

        c->partFlags &= 0xFFB01FF7;
        PARTS_LEN(c) = 0.0f;
    }
    for (j = 0; j < self->partNum; j++) {
        cOmBase *p = childAtRange(self, &f.count, j, 0);
        cParts *p1 = p ? p->next : 0;
        cParts *p2 = p1 ? p1->next : 0;
        IkLink *l;
        cVec *dir;                      /* kept: without it "372 for 374 instructions" */

        l = links;
        while (l->part != 0x7F && l->part != j)
            l++;
        if (l->axis == 0 || p == 0 || p1 == 0 || p2 == 0)
            continue;
        self->objFlags |= CMODEL_F_NEAR;
        p->partFlags |= 0x6000;
        p2->partFlags |= CPARTS_ZERO_UNKEYED_ROT;
        VU0_ZERO_VSUB_XYZ_MEM(&f.up, 0, &p1->invPos, &p->invPos);
        CVEC_COPY(f.v, &f.up);
        func_001507B8(&f.v.x, &f.v.x, &self->scale.x);
        PARTS_LEN(p) = __builtin_sqrtf(capVu0LengthSq(&f.v));
        VU0_LQC2(4, D_003BD8C0, 0);
        VU0_SQC2_MEM(4, &f.up, 0);
        /* The cases in retail's code order (0x1526B8..0x152724; table D_0041EDC0). */
        switch (l->axis) {
        case 1:
            f.up.x = 0.0f;
            f.up.y = 0.0f;
            f.up.z = 1.0f;
            break;
        case 2:
            f.up.x = 0.0f;
            f.up.y = 0.0f;
            f.up.z = -1.0f;
            break;
        case 5:
            f.up.x = 0.0f;
            f.up.y = 1.0f;
            f.up.z = 0.0f;
            break;
        case 6:
            f.up.x = 0.0f;
            f.up.y = -1.0f;
            f.up.z = 0.0f;
            break;
        case 4:
            f.up.x = 1.0f;
            f.up.y = 0.0f;
            f.up.z = 0.0f;
            break;
        case 3:
            f.up.x = -1.0f;
            f.up.y = 0.0f;
            f.up.z = 0.0f;
            break;
        }
        /* A link along one axis: 0x30000 for x, 0x50000 for y, 0x90000 for z (0x15272C). */
        if (f.v.y == 0.0f && f.v.z == 0.0f)
            p->partFlags |= 0x30000;
        else if (f.v.x == 0.0f && f.v.z == 0.0f)
            p->partFlags |= 0x50000;
        else if (f.v.x == 0.0f && f.v.y == 0.0f)
            p->partFlags |= 0x90000;
        else
            p->partFlags &= 0xFFF0FFFF;
        dir = &f.dir;
        VU0_ZERO_VSUB_XYZ_MEM(&f.q, 0, &p2->invPos, &p1->invPos);
        VU0_LQC2(4, &f.q, 0);
        VU0_SQC2_MEM(4, &f.dir, 0);
        f.v.x = f.dir.x;
        f.v.y = f.dir.y;
        f.v.z = f.dir.z;
        func_001507B8(&f.v.x, &f.v.x, &self->scale.x);
        PARTS_LEN(p1) = __builtin_sqrtf(capVu0LengthSq(&f.v));
        VU0_ZERO_VSUB_XYZ_MEM(&f.t, 0, &p->invPos, &p2->invPos);
        VU0_LQC2(4, &f.t, 0);
        VU0_SQC2_MEM(4, &f.q, 0);
        cVec_unitOf(&f.t, &f.q);
        VU0_LQC2(4, &f.t, 0);
        VU0_SQC2_MEM(4, &f.dir, 0);
        Quaternion_SetCoordinateRotationZ(&f.q, dir, &f.up);
        /* The quaternion inverted in place, then copied to the part (0x15290C..0x1529A0). */
        {
            float n = 1.0f / (f.q.x * f.q.x + f.q.y * f.q.y + f.q.z * f.q.z + f.q.w * f.q.w);
            float *dq = PARTS_QUAT(p);

            f.q.x = -f.q.x * n;
            f.q.w = f.q.w * n;
            f.q.y = -f.q.y * n;
            f.q.z = -f.q.z * n;
            dq[0] = f.q.x;
            dq[1] = f.q.y;
            dq[2] = f.q.z;
            dq[3] = f.q.w;
        }
        VU0_LQC2(4, D_003BD8A0, 0);
        VU0_SQC2_MEM(4, &f.pt, 0);
        Quat_rotatePoint(&f.t, &f.q, &f.pt);
        CVEC_PUT(PARTS_TIP(p), f.t);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00152448);
#endif

}
