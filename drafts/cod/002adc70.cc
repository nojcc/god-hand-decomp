/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_002ADC70: 1 word differs (of 184). At 0x2ADEBC retail adds self and the index in the
 * order addu $v0, $s1, $v0; this build adds them the other way round. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/libm.h"

/* No C definition or declaration exists; retail reads a0..a3, t0 and t1 at entry
 * (0x136648..0x136660), and this caller ignores v0 (0x2ADD50). */
extern void func_00136640(cVec *a0, cVec *a1, cVec *b0, cVec *b1, cVec *outA,
                          cVec *outB);

/* File-local views. A segment's two points go to func_00136640 (0x2ADD34, 0x2ADD38), its flag
 * is tested at 0x2ADCE0, and segments are 0x18 apart (0x2ADF0C). A hit holds a segment point
 * (0x2ADE7C, 0x2ADEC0) and the push for it (0x2ADE8C); func_002AE1C8 adds each push to its
 * point (002ae1c8.c:11-15). */
typedef struct PushSeg {
    cVec *a;
    cVec *b;
    char unk8[0xC];
    unsigned char active;
    char unk15[3];
} PushSeg;

typedef struct PushHit {
    cVec *pos;
    char unk4[0xC];
    cVec push;
} PushHit;

typedef struct PushList {
    char unk0[0x8];
    int segCount;                       /* 0x8 (0x2ADCC8) */
    int hitCount;                       /* 0xC (0x2ADCB8) */
    char unk10[0x4];
    PushSeg *segs;                      /* 0x14 (0x2ADCD4) */
    char unk18[0x8];
    PushHit hits[0x80];
} PushList;

/* Does nothing when 0x80 hits are listed (0x2ADCB8). Otherwise, for each segment whose flag is
 * set (0x2ADCE0; others are skipped), func_00136640 gets the segment's points, center and
 * center + (0, height, 0), and writes hit and q (0x2ADCEC..0x2ADD4C). When |hit - q|^2 <
 * radius^2 and two more hits fit (0x2ADD50..0x2ADD98), the unit vector along hit - q times
 * radius - |hit - q| (0x2ADDA0..0x2ADE50) is listed as the push for both segment points
 * (0x2ADE54..0x2ADEF8); otherwise the segment adds nothing. */
__attribute__((section(".text.func_002ADC70")))
void func_002ADC70(PushList *self, cVec *center, float radius, float height)
{
    int i;
    PushSeg *seg;

    if (self->hitCount >= 0x80)
        return;
    /* One pass: without it self and sp + 0x50 swap s1 and s0 (retail 0x2ADC7C, 0x2ADDFC). */
    do {
        seg = self->segs;
        for (i = 0; i < self->segCount; i++, seg++) {
            cVec hit;
            cVec q;
            cVec ret_;
            float lsq;

            if (seg->active == 0)
                continue;
            CVEC_ZERO(hit);
            CVEC_ZERO(q);
            {
                cVec off;
                cVec tmp_;
                /* The copy out of tmp_ reads through t_, formed before off (0x2ADCFC). */
                cVec *t_ = &tmp_;
                /* Retail stores off.w through the pointer the add reads off from (0x2ADD0C,
                 * 0x2ADD1C) and x, y, z by name (0x2ADD00..0x2ADD08). */
                cVec *o_ = &off;

                off.x = 0.0f;
                off.y = height;
                off.z = 0.0f;
                o_->w = 1.0f;
                {
                    cVec *a_ = center;
                    cVec *b_ = o_;

                    VU0_LQC2(4, a_, 0);
                    VU0_SQC2_MEM(4, &tmp_, 0);
                    VU0_VADD_XYZ_IP(&tmp_, 0, b_);
                    VU0_LQC2(4, t_, 0);
                    VU0_SQC2_MEM(4, &ret_, 0);
                }
            }
            func_00136640(seg->a, seg->b, center, &ret_, &hit, &q);
            {
                cVec tmp_;

                CVEC_SUB(&hit, &q);
            }
            lsq = capVu0LengthSq(&ret_);
            if (lsq < radius * radius && self->hitCount + 1 < 0x80) {
                cVec r;
                cVec t;
                float k;

                {
                    cVec n;

                    cVec_unitOf(&n, &ret_);
                    CVEC_COPY(t, &n);
                }
                k = radius - sqrtf(lsq);
                {
                    cVec tmp_;

                    CVEC_COPY(tmp_, &t);
                    CVEC_MUL_SCALAR(tmp_, k);
                    CVEC_COPY(r, &tmp_);
                }
                ret_.x = r.x;
                ret_.y = r.y;
                ret_.z = r.z;
                self->hits[self->hitCount].pos = seg->a;
                cVec_copy3(&self->hits[self->hitCount].push, &ret_);
                self->hitCount++;
                /* Pointer form: hits[hitCount] adds an instruction to this store
                 * (retail 0x2ADEB4..0x2ADEC0). */
                (self->hits + self->hitCount)->pos = seg->b;
                cVec_copy3(&self->hits[self->hitCount].push, &ret_);
                self->hitCount++;
            }
        }
    } while (0);
}
#else
INCLUDE_ASM("asm/nonmatching", func_002ADC70);
#endif

}
