/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * IK_InverseKinematics: same frame as retail (0x1B0), 448 words against 462. Retail keeps
 * four loop invariants in stack slots (0x152A88..0x152AB4: &up, &tmp_, &mInv and the
 * ~0x200000 mask) and loads 1.0f at each use (0x152CA8, 0x153078); this build hoists 1.0f
 * into f20 and recomputes the addresses. Retail also stores the min's 0.15f to sp+0xF0
 * (0x152DC4) and never reads it back; this build has no such store. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cObjBase.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"

/* No header declares these. The types are the definitions' (0014b9a0.c:137, 00153808.c:17,
 * 00149eb8.c:6, 00153808.c:14 for sceVu0MulMatrix) or other callers' (0012ce20.c:4,
 * 00198000.cc:23); Circle_line2 and drawArrow3D are empty in retail (000000.c:120-126) and
 * follow the calls (0x152BA0, 0x152CFC), func_001501D0 the call at 0x153114, and
 * func_00153158 its draft (drafts/cod/00153158.cc). Circle_line2 takes char *, as 0012ce20.c
 * declares it, hence the (char *) on the vectors passed to it. */
extern int Circle_line2(char *a0, int x, float f1, int a2, int a3);
extern void drawArrow3D(cVec *from, cVec *to, unsigned int color, float size);
extern void drawLocator(void *m, float size);
extern void cModel_aimIkPart(cOmBase *model, cParts *part, cVec *target);
extern void func_00153158(cParts *a, cParts *b, cParts *c);
extern void func_00147C88(void *a0, void *a1, int a2);
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(void *part, int objFlags);
extern void sceVu0MulMatrix(float *dst, float *a, float *b);

/* cParts names nothing inside unk158 (cModel.h:259): the bone length at 0x158 (read at
 * 0x152C1C, 0x152C20) and the foot lift at 0x1B0 (0x152D30, 0x152DE4, 0x152E10). */
#define PARTS_LEN(p)  (*(float *)((char *)(p) + 0x158))
#define PARTS_LIFT(p) (*(float *)((char *)(p) + 0x1B0))

static __inline__ float ik_min(const float &v, const float &hi)
{
    return v < hi ? v : hi;
}

/* For each part a of the model's list (next, 0x144) with flags 0x2000 and 0x400000 and not
 * 0x1000 (0x152AC0..0x152ADC): clear 0x400000, take b = a->next and c = b->next, and aim the
 * chain at a target, which is c's anchor through the model matrix when c has 0x200000
 * (0x152B0C), otherwise c's position, or c->next's when a has 0x4000 (0x152B30).
 * When unk258 is not negative (0x152BAC), a ray down through the target (ChkLine, 0x152C68)
 * sets its height: with bit 30 of unk258 clear (0x152D10) the lift at 0x1B0 steps toward the
 * hit, scaled by 0.28 up or 0.7 down while d.y is within 0.01 (0x152D60, 0x152D70), and held
 * to -0.3..0.15 (0x152DC0, 0x152DD4); with it set the target takes the hit height and the lift
 * is cleared. On a hit (0x152E14) the target rises by c's scaled anchor height when that
 * height is positive (0x152E60). Bit 0 of D_00747A2C draws the locator, circles and arrow
 * (0x152B68, 0x152C7C, 0x152E70). With 0x4000, c is aimed by cModel_aimIkPart (0x152EA0);
 * otherwise it takes the model matrix and the target position (0x152EC0). func_00153158
 * solves the two bones; then a and b, their anchors kept (0x152F44, 0x152FA4), and c get
 * local matrices from their parents' inverses, c first placed at b's offset turned by its
 * parent with 0x4000 (0x153010). c's 0x200000 is cleared (0x1530F0) and, with 0x4000,
 * c->next is rebuilt (0x1530FC). */
__attribute__((section(".text.IK_InverseKinematics")))
void IK_InverseKinematics(void *ik, void *self)
{
    /* cModelFn.h:15 takes void *; the callers pass the object (00276228.c:28). */
    cObjBase *obj = (cObjBase *)self;
    float mInv[4][4];
    cVec d;
    cParts *a;

    {
        cVec tmp_;

        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, obj->pos, &obj->posA);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &d, 0);
    }
    for (a = obj->next; a != 0; a = a->next) {
        cParts *b;
        cParts *c;
        cVec tgt;
        float *inv;
        float *cm;

        if (a->partFlags & 0x2000)
        if (!(a->partFlags & 0x1000))
        if (a->partFlags & 0x400000) {
            b = a->next;
            a->partFlags &= ~0x400000;
            c = b->next;
            CVEC_ZERO(tgt);
            if (c->partFlags & 0x200000) {
                sceVu0ApplyMatrix(&tgt, obj->mtx, c->anchor);
            } else {
                CVEC_ASSIGN(tgt, (a->partFlags & 0x4000) ? c->next->pos : c->pos);
            }
            if (D_00747A2C.unk00 & 1) {
                drawLocator(obj->mtx, 0.3f);
                Circle_line2((char *)&tgt, 0x809314FF, 0.1f, 1, 1);
            }
            if (obj->unk258 >= 0) {
                int r;

                {
                    cVec hit;
                    cVec from;
                    cVec to;

                    CVEC_COPY(hit, &tgt);
                    CVEC_COPY(from, &tgt);
                    CVEC_COPY(to, &tgt);
                    from.y = to.y = obj->pos->y;
                    from.y += (PARTS_LEN(a) + PARTS_LEN(b)) * 0.6f;
                    /* ik is the one float at cObjBase 0x448 (cObjBase.h:130). */
                    to.y -= *(float *)ik * b->scaleCalc.y + c->anchor->y * obj->scale.y;
                    r = ChkLine(&from, &to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1);
                    if (D_00747A2C.unk00 & 1) {
                        Circle_line2((char *)&hit, 0x8000FFFF, 0.15f, 1, 1);
                        {
                            cVec ret_;
                            cVec up;
                            cVec tmp_;

                            cVec_set4(&up, 0.0f, c->anchor->y, 0.0f, 1.0f);
                            CVEC_ADD(&hit, &up);
                            drawArrow3D(&hit, &ret_, 0x8000FFFF, 0.0f);
                        }
                    }
                    if (!(obj->unk258 & 0x40000000)) {
                        float v = hit.y - tgt.y + c->anchor->y * obj->scale.y - PARTS_LIFT(a);

                        if (__builtin_fabsf(d.y) <= 0.01f) {
                            if (v >= 0.0f)
                                v *= 0.28f;
                            else
                                v *= 0.7f;
                        }
                        if (v < -0.3f)
                            v = -0.3f;
                        PARTS_LIFT(a) += ik_min(v, 0.15f);
                        tgt.y += PARTS_LIFT(a) - c->anchor->y * obj->scale.y;
                    } else {
                        tgt.y = hit.y;
                        PARTS_LIFT(a) = 0.0f;
                    }
                }
                if (r != 0) {
                    cVec p;

                    CVEC_ZERO(p);
                    p.x = tgt.x;
                    p.z = tgt.z;
                    p.y = tgt.y + c->anchor->y * obj->scale.y;
                    if (tgt.y < tgt.y + c->anchor->y)
                        tgt.y = p.y;
                }
            }
            if (D_00747A2C.unk00 & 1)
                Circle_line2((char *)&tgt, 0x80FFBF00, 0.2f, 1, 1);
            if (a->partFlags & 0x4000) {
                cm = c->mtx;
                /* The definition takes cOmBase * (00153808.c:17). */
                cModel_aimIkPart((cOmBase *)self, c, &tgt);
                inv = &mInv[0][0];
            } else {
                sceVu0MulMatrix(c->mtx, obj->mtx, c->mtxLocal);
                CVEC_PUT(c->pos, tgt);
                cm = c->mtx;
                inv = &mInv[0][0];
                sceVu0InversMatrix(&mInv[0][0], c->parent->mtx);
                sceVu0MulMatrix(c->mtxLocal, &mInv[0][0], cm);
            }
            {
                cVec keep;

                func_00153158(a, b, c);
                sceVu0InversMatrix(inv, a->parent->mtx);
                CVEC_COPY(keep, a->anchor);
                sceVu0MulMatrix(a->mtxLocal, inv, a->mtx);
                CVEC_PUT(a->anchor, keep);
                func_00147C88(&a->rot, a, 0);
                cParts_calcLocal(a);
                sceVu0InversMatrix(inv, b->parent->mtx);
                CVEC_ASSIGN(keep, b->anchor);
                sceVu0MulMatrix(b->mtxLocal, inv, b->mtx);
                CVEC_PUT(b->anchor, keep);
                func_00147C88(&b->rot, b, 0);
                cParts_calcLocal(b);
                if (a->partFlags & 0x4000) {
                    cVec v;
                    cVec tmp_;

                    VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &b->invPos, &c->invPos);
                    VU0_LQC2(4, &tmp_, 0);
                    VU0_SQC2_MEM(4, &v, 0);
                    sceVu0ApplyMatrix(&v, c->parent->mtx, &v);
                    CVEC_PUT(c->pos, v);
                    c->pos->w = 1.0f;
                    sceVu0InversMatrix(inv, c->parent->mtx);
                    sceVu0MulMatrix(c->mtxLocal, inv, cm);
                    func_00147C88(&c->rot, c, 0);
                    cParts_calcLocal(c);
                } else {
                    sceVu0InversMatrix(inv, c->parent->mtx);
                    sceVu0MulMatrix(c->mtxLocal, inv, cm);
                }
                c->partFlags &= ~0x200000;
                if (a->partFlags & 0x4000) {
                    cParts *n = c->next;

                    cParts_calcLocal(n);
                    func_001501D0(n, obj->objFlags);
                }
            }
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatching", IK_InverseKinematics);
#endif

}
