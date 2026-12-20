/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) for the slot order: d1, d2 and r each
 * take the slot their subtraction's temporary used before them (0x10 -> 0x0, 0x20 -> 0x10,
 * 0x30 -> 0x20 at 0x13668C..0x1366E8).
 * Not matching yet: 266 words where retail has 272. Retail stores each clamp's upper bound
 * 1.0 to its own stack slot and never reads it (0x1367B8, 0x136810, 0x136898, 0x136908,
 * 0x13695C; frame 0x140), which no clamp form tried here gives (frame 0x120); and it pads
 * three divides with one nop (0x136818, 0x136888, 0x1368C8) where fdiv gives two. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern float sceVu0InnerProduct(cVec *a, cVec *b);

/* n limited to lo..hi. */
static __inline__ float clamp01(float n, float lo, float hi)
{
    if (n < lo)
        return lo;
    if (n > hi)
        return hi;
    return n;
}

/* The closest points c1 on segment p1-q1 and c2 on segment p2-q2, at fractions s and t
 * along them. With d1 = q1 - p1, d2 = q2 - p2, r = p1 - p2, a = d1.d1, e = d2.d2, f = d2.r
 * (0x13668C..0x136730): when a and e are both at most 0.01 (0x136734, 0x136744), c1 = p1
 * and c2 = p2 and it returns (0x13674C..0x13678C). When only a is, s = 0 and t = f / e
 * clamped to 0..1 (0x136798..0x1367E4). Otherwise c = d1.r (0x1367E8); when e is at most
 * 0.01 (0x1367F8), t = 0 and s = -c / a clamped. Otherwise b = d1.d2 and denom = ae - b^2
 * (0x13683C..0x136858); s = (bf - ce) / denom clamped, or 0 when denom is 0 (0x136864);
 * t = (bs + f) / e (0x1368C8); t below 0 (0x1368D4) gives t = 0 and s = -c / a clamped,
 * t above 1 (0x136930) gives t = 1 and s = (b - c) / a clamped. Then c1 = p1 + s d1 and
 * c2 = p2 + t d2 (0x13697C..0x136A3C), each copy skipped when the output is the result
 * slot (0x1369C4, 0x136A24). */
__attribute__((section(".text.func_00136640")))
void func_00136640(cVec *p1, cVec *q1, cVec *p2, cVec *q2, cVec *c1, cVec *c2)
{
    float s;
    float t;
    cVec d1;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, q1, p1);
        CVEC_COPY(d1, &o);
    }
    cVec d2;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, q2, p2);
        CVEC_COPY(d2, &o);
    }
    cVec r;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, p1, p2);
        CVEC_COPY(r, &o);
    }
    float a = sceVu0InnerProduct(&d1, &d1);
    float e = sceVu0InnerProduct(&d2, &d2);
    float f = sceVu0InnerProduct(&d2, &r);

    if (a <= 0.01f && e <= 0.01f) {
        CVEC_PUT(c1, *p1);
        CVEC_PUT(c2, *p2);
        return;
    }
    if (a <= 0.01f) {
        s = 0.0f;
        t = clamp01(f / e, 0.0f, 1.0f);
    } else {
        float c = sceVu0InnerProduct(&d1, &r);

        if (e <= 0.01f) {
            t = 0.0f;
            s = clamp01(-c / a, 0.0f, 1.0f);
        } else {
            float b = sceVu0InnerProduct(&d1, &d2);
            float denom = a * e - b * b;

            if (denom != 0.0f) {
                s = clamp01((b * f - c * e) / denom, 0.0f, 1.0f);
            } else {
                s = 0.0f;
            }
            t = (b * s + f) / e;
            if (t < 0.0f) {
                t = 0.0f;
                s = clamp01(-c / a, 0.0f, 1.0f);
            } else if (t > 1.0f) {
                t = 1.0f;
                s = clamp01((b - c) / a, 0.0f, 1.0f);
            }
        }
    }
    {
        cVec ret_;
        cVec m;
        {
            cVec o;

            CVEC_COPY(o, &d1);
            CVEC_MUL_SCALAR(o, s);
            CVEC_COPY(m, &o);
        }
        {
            cVec o;

            CVEC_COPY(o, p1);
            CVEC_ADD_TO(o, &m);
            CVEC_COPY(ret_, &o);
        }
        CVEC_FROM_RET(*c1);
    }
    {
        cVec ret_;
        cVec m;
        {
            cVec o;

            CVEC_COPY(o, &d2);
            CVEC_MUL_SCALAR(o, t);
            CVEC_COPY(m, &o);
        }
        {
            cVec o;

            CVEC_COPY(o, p2);
            CVEC_ADD_TO(o, &m);
            CVEC_COPY(ret_, &o);
        }
        CVEC_FROM_RET(*c2);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00136640);
#endif

}
