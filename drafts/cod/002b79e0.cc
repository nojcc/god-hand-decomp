/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * cObjSimple_MoveRing: same length as retail and the same frame (0x130); what differs is
 * register choice (self in s5 against retail's s4) and the scheduling of each vector's
 * stores and address loads. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"
#include "godhand/capVu0.h"

/* No header declares it; limb is tested unsigned (sltiu at 0x2B80FC), lean and swing arrive
 * in f12 and f13 (0x2B80E4, 0x2B80EC). */
extern void cObjSimple_SwingLimb(cObjSimple *self, unsigned int limb, float lean, float swing);

/* cObjSimple.h:55 declares two ring positions; retail also reads and writes a second pair
 * at 0x3020 and 0x3030 (0x2B7FF8, 0x2B8030). The cast is to cVec, which the CVEC macros take
 * (cVec.h:98); both are four floats, 16-byte aligned (cObjSimple.h:26, cVecType.h). */
#define RING_POS(self, i) (&((cObjSimpleVec *)(self)->ringPos)[i])
#define RING_VEC(self, i) ((cVec *)RING_POS(self, i))

static __inline__ cOmBase *childAtRange(cObjSimple *s, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, s->partNum) & 0xFF) {
        return s->children[idx];
    }
    return 0;
}

__attribute__((section(".text.cObjSimple_MoveRing")))
void cObjSimple_MoveRing(cObjSimple *self)
{
    float len[2];
    float swing;
    float lean;
    cOmBase *a;
    cOmBase *b;

    /* Two ring pairs, the same steps for each: children 8 and 10 with ringPos[0..1] and
     * limbs 0..2 (0x2B7A24..0x2B7D50), children 14 and 16 with ringPos[2..3] and limbs 3..5
     * (0x2B7D54..0x2B8088). A pair whose child index is not below partNum is skipped, and its
     * limbs get lean and swing 0 (beqz at 0x2B7A8C, 0x2B7A94, 0x2B7DC4, 0x2B7DCC). Otherwise
     * lean comes from the pair's slope, swing from len[0] and the clamped (to -1..1, at
     * 0x2B7C4C and 0x2B7C6C, 0x2B7F84 and 0x2B7FA4) dot product of the ring and child
     * directions, and the child positions become the new ring positions. len[1] is stored
     * (0x2B7B94, 0x2B7ECC) and never read. */

    swing = 0.0f;
    lean = 0.0f;
    a = childAtRange(self, 8, 0);
    b = childAtRange(self, 10, 0);
    if (a != 0 && b != 0) {
        cVec d;

        CVEC_ZERO(d);
        {
            cVec ret_;
            cVec pb;
            cVec pa;
            cVec tmp_;

            cVec_set4(&pb, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
            cVec_set4(&pa, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
            CVEC_SUB(&pb, &pa);
            d.x = ret_.x;
            d.y = ret_.y;
            d.z = ret_.z;
        }
        {
            float h;

            FPU_SQRT_S(h, d.x * d.x + d.z * d.z);
            lean = capVu0Sin(-capVu0Atan2(d.y, h)) * 0.03f;
        }
        {
            cVec t;

            cVec_set4(&t, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
            len[0] = capVu0MagnitudeXZ(&t.x, &RING_POS(self, 0)->x);
        }
        {
            cVec t;

            cVec_set4(&t, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
            len[1] = capVu0MagnitudeXZ(&t.x, &RING_POS(self, 1)->x);
        }
        {
            cVec f;
            float k;

            CVEC_ZERO(f);
            {
                CVEC_TEMPS;

                CVEC_SUB(RING_VEC(self, 0), RING_VEC(self, 1));
                d.x = ret_.x;
                d.y = ret_.y;
                d.z = ret_.z;
            }
            {
                cVec ret_;
                cVec pb;
                cVec tmp_;

                cVec_set4(&pb, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
                CVEC_SUB(&pb, RING_VEC(self, 0));
                f.x = ret_.x;
                f.y = ret_.y;
                f.z = ret_.z;
            }
            k = 2.0f * (d.x * f.x + d.y * f.y + d.z * f.z - 0.5f);
            if (k > 1.0f)
                k = 1.0f;
            if (k < -1.0f)
                k = -1.0f;
            swing = -k * (len[0] * 0.1f);
            {
                cVec t;

                cVec_set4(&t, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
                CVEC_ASSIGN_VEC(*RING_VEC(self, 0), t);
            }
            {
                cVec t;

                cVec_set4(&t, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
                CVEC_ASSIGN_VEC(*RING_VEC(self, 1), t);
            }
        }
    }
    lean *= 0.5f;
    swing *= 0.5f;
    cObjSimple_SwingLimb(self, 0, lean, swing);
    cObjSimple_SwingLimb(self, 1, lean, swing);
    cObjSimple_SwingLimb(self, 2, lean, swing);
    swing = 0.0f;
    lean = 0.0f;
    a = childAtRange(self, 14, 0);
    b = childAtRange(self, 16, 0);
    if (a != 0 && b != 0) {
        cVec d;

        CVEC_ZERO(d);
        {
            cVec ret_;
            cVec pb;
            cVec pa;
            cVec tmp_;

            cVec_set4(&pb, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
            cVec_set4(&pa, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
            CVEC_SUB(&pb, &pa);
            d.x = ret_.x;
            d.y = ret_.y;
            d.z = ret_.z;
        }
        {
            float h;

            FPU_SQRT_S(h, d.x * d.x + d.z * d.z);
            lean = capVu0Sin(-capVu0Atan2(d.y, h)) * 0.03f;
        }
        {
            cVec t;

            cVec_set4(&t, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
            len[0] = capVu0MagnitudeXZ(&t.x, &RING_POS(self, 2)->x);
        }
        {
            cVec t;

            cVec_set4(&t, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
            len[1] = capVu0MagnitudeXZ(&t.x, &RING_POS(self, 3)->x);
        }
        {
            cVec f;
            float k;

            CVEC_ZERO(f);
            {
                CVEC_TEMPS;

                CVEC_SUB(RING_VEC(self, 2), RING_VEC(self, 3));
                d.x = ret_.x;
                d.y = ret_.y;
                d.z = ret_.z;
            }
            {
                cVec ret_;
                cVec pb;
                cVec tmp_;

                cVec_set4(&pb, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
                CVEC_SUB(&pb, RING_VEC(self, 2));
                f.x = ret_.x;
                f.y = ret_.y;
                f.z = ret_.z;
            }
            k = 2.0f * (d.x * f.x + d.y * f.y + d.z * f.z - 0.5f);
            if (k > 1.0f)
                k = 1.0f;
            if (k < -1.0f)
                k = -1.0f;
            swing = -k * (len[0] * 0.1f);
            {
                cVec t;

                cVec_set4(&t, b->mtx[12], b->mtx[13], b->mtx[14], 1.0f);
                CVEC_ASSIGN_VEC(*RING_VEC(self, 2), t);
            }
            {
                cVec t;

                cVec_set4(&t, a->mtx[12], a->mtx[13], a->mtx[14], 1.0f);
                CVEC_ASSIGN_VEC(*RING_VEC(self, 3), t);
            }
        }
    }
    lean *= 0.5f;
    swing *= 0.5f;
    cObjSimple_SwingLimb(self, 3, lean, swing);
    cObjSimple_SwingLimb(self, 4, lean, swing);
    cObjSimple_SwingLimb(self, 5, lean, swing);
    self->swingAccum = 0.0f;
}

#else
INCLUDE_ASM("asm/nonmatching", cObjSimple_MoveRing);
#endif

}
