extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cEmLinked.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"

/* The record's kind word, its two matrices and its height: PushSphere
 * (cEmLinked.h:25) leaves 0x00..0x90 and 0xB4 unnamed. */
#define PUSH_KIND(s)    (*(int *)&(s)->unk00[0])
#define PUSH_TOWORLD(s) ((void *)&(s)->unk00[0x10])
#define PUSH_TOLOCAL(s) ((void *)&(s)->unk00[0x50])
#define PUSH_HEIGHT(s)  (*(float *)&(s)->unkB4[0])

/* m * *a into ret_: CVEC_SET_APPLY without its operator=. Retail copies ret_
 * out with no self-check after these applies (0x107840, 0x107BBC), which
 * cVec_copy3 gives; CVEC_SET_APPLY's check stays in the code (0x107B7C). */
#define PUSH_APPLY(m, a)                                        \
    {                                                           \
        cVec *a_ = (a);                                         \
        void *m_ = (m);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        sceVu0ApplyMatrix(t_, m_, t_);                          \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* func_00107360: push the segment start..end out of every record in list
 * (0x105020, 0x105190 and 0x10530C call it). A record whose word at 0x00 is 0
 * is a sphere (centre 0x90, radius 0xB0): both ends move along the
 * perpendicular from the centre to the segment (0x1075A4..0x107804). Any other
 * record is a cylinder: the ends go through its matrix at 0x50, are pushed out
 * of radius 0xB0 in x/z when the closest point's y is within 0..height 0xB4,
 * and come back through its matrix at 0x10 (0x107808..0x107BD0). Returns early
 * when list is null (0x1073C0) or the segment has no length (0x107548).
 *
 * Still differs from retail: retail sets &ret_ up in $19 inside the loop
 * (0x107A8C) where this hoists it and spills it, and the loop's register
 * choice follows from that. */
void func_00107360(cVec *end, cVec *start, PushSphereList *list)
{
    cVec p0;
    cVec p1;
    cVec seg;
    cVec dir;
    PushSphere *s;
    unsigned int i;
    float len2;
    float len;
    float inv;

    CVEC_ZERO(p0);
    CVEC_ZERO(p1);
    CVEC_ZERO(seg);
    CVEC_ZERO(dir);
    if (list == 0) {
        return;
    }
    CVEC_ASSIGN(p0, start);
    CVEC_ASSIGN(p1, end);
    {
        CVEC_TEMPS;

        /* retail builds end - start in ret_ and never reads it (0x107408..0x107420), with
         * &tmp_ set up before the copies (0x1073EC) */
        {
            cVec *a_ = &p1;
            cVec *b_ = &p0;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
        }
        seg.x = p1.x - p0.x;
        seg.y = p1.y - p0.y;
        seg.z = p1.z - p0.z;
        if (seg.x == 0.0f && seg.y == 0.0f && seg.z == 0.0f) {
            seg.y = 1.0f;
        }
        cVec_unitOf(&tmp_, &seg);
        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
        cVec_copy3(&dir, &ret_);
        len2 = seg.x * seg.x + seg.y * seg.y + seg.z * seg.z;
    }
    FPU_SQRT_S(len, len2);
    if (len == 0.0f) {
        return;
    }
    /* retail starts one record back and steps first (0x10757C, 0x107594, 0x107BE4) */
    s = list->sphere - 1;
    inv = 1.0f / len2;
    for (i = list->num; i-- != 0;) {
        s++;
        if (PUSH_KIND(s) == 0) {
            cVec perp;
            CVEC_TEMPS;
            float t;
            float r2;
            float dist2;
            float push;
            float d0;
            float d1;

            CVEC_ZERO(perp);
            t = (s->center[0] - p0.x) * seg.x + (s->center[1] - p0.y) * seg.y +
                (s->center[2] - p0.z) * seg.z;
            r2 = s->radius * s->radius;
            perp.x = dir.x * (t * inv) + p0.x - s->center[0];
            perp.y = dir.y * (t * inv) + p0.y - s->center[1];
            perp.z = dir.z * (t * inv) + p0.z - s->center[2];
            dist2 = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
            if (r2 <= dist2) {
                continue;
            }
            d0 = (s->center[0] - p0.x) * (s->center[0] - p0.x) +
                 (s->center[1] - p0.y) * (s->center[1] - p0.y) +
                 (s->center[2] - p0.z) * (s->center[2] - p0.z);
            d1 = (s->center[0] - p1.x) * (s->center[0] - p1.x) +
                 (s->center[1] - p1.y) * (s->center[1] - p1.y) +
                 (s->center[2] - p1.z) * (s->center[2] - p1.z);
            if (r2 < d0 && r2 < d1 && (t < 0.0f || len2 <= t)) {
                continue;
            }
            FPU_SQRT_S(push, dist2);
            push = s->radius - push;
            if (perp.x == 0.0f && perp.y == 0.0f && perp.z == 0.0f) {
                perp.y = 1.0f;
            }
            cVec_unitOf(&tmp_, &perp);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            perp.x = ret_.x * push;
            perp.y = ret_.y * push;
            perp.z = ret_.z * push;
            p0.x += perp.x;
            p0.y += perp.y;
            p0.z += perp.z;
            p1.x += perp.x;
            p1.y += perp.y;
            p1.z += perp.z;
        } else {
            cVec a;
            cVec b;
            cVec e;
            cVec f;
            cVec g;
            CVEC_TEMPS;
            float proj;
            float le2;
            float r2;
            float t;
            float d2;
            float push;
            float d0;
            float d1;

            CVEC_ZERO(a);
            CVEC_ZERO(b);
            CVEC_ZERO(e);
            CVEC_ZERO(f);
            CVEC_ZERO(g);
            PUSH_APPLY(PUSH_TOLOCAL(s), &p0);
            cVec_copy3(&a, &ret_);
            PUSH_APPLY(PUSH_TOLOCAL(s), &p1);
            cVec_copy3(&b, &ret_);
            e.x = b.x - a.x;
            e.y = 0.0f;
            e.z = b.z - a.z;
            f.x = b.x - a.x;
            f.y = b.y - a.y;
            f.z = b.z - a.z;
            proj = -a.x * e.x + -a.z * e.z;
            le2 = e.x * e.x + e.z * e.z;
            r2 = s->radius * s->radius;
            d0 = a.x * a.x + a.z * a.z;
            d1 = b.x * b.x + b.z * b.z;
            if (r2 < d0 && r2 < d1 && (proj < 0.0f || le2 <= proj)) {
                continue;
            }
            t = proj / le2;
            if (e.x == 0.0f && e.z == 0.0f) {
                e.x = 1.0f;
            }
            cVec_unitOf(&tmp_, &f);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            cVec_copy3(&f, &ret_);
            g.x = ret_.x * t + a.x;
            g.y = ret_.y * t + a.y;
            g.z = ret_.z * t + a.z;
            if (g.y < 0.0f || PUSH_HEIGHT(s) < g.y) {
                continue;
            }
            g.y = 0.0f;
            d2 = g.x * g.x + g.z * g.z;
            if (s->radius * s->radius <= d2) {
                continue;
            }
            FPU_SQRT_S(push, d2);
            push = s->radius - push;
            if (g.x == 0.0f && g.z == 0.0f) {
                continue;
            }
            cVec_unitOf(&tmp_, &g);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            g.x = ret_.x * push;
            g.y = ret_.y * push;
            g.z = ret_.z * push;
            a.x += g.x;
            a.y += g.y;
            a.z += g.z;
            b.x += g.x;
            b.y += g.y;
            b.z += g.z;
            CVEC_SET_APPLY(p0, PUSH_TOWORLD(s), &a);
            PUSH_APPLY(PUSH_TOWORLD(s), &b);
            cVec_copy3(&p1, &ret_);
        }
    }
    CVEC_PUT(start, p0);
    CVEC_PUT(end, p1);
}

#else
INCLUDE_ASM("asm/nonmatching", func_00107360);
#endif

}
