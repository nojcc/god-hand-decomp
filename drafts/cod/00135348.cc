/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_00135348: same frame (0x1A0) and slots as retail, 498 words against 495. Retail pads
 * its five divides with 1, 2, 2, 1 and 2 nops (0x135738, 0x13583C, 0x135944, 0x1359CC,
 * 0x1359D4); every one follows an FP op that writes its divisor, so no fp_hazard_rules set
 * gives all five. Retail also gives s3 the address of the 0x50 temporary after the first
 * test (0x135518) and never reloads its spills at 0xB0 and 0xB4; this build reloads 0xB4
 * into s3 for &m and rebuilds sp+0x50 with addiu. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"

/* No header declares it; the types are the definition's (0030a348.c:8). */
extern float sceVu0InnerProduct(void *a0, void *a1);

/* Each of these builds its result in a temporary and copies it out, the way retail does at
 * every vector operation (0x1353A4..0x1353C0 for the first subtraction). */
#define TRI_SUB(d, x, y)                                        \
    {                                                           \
        cVec t_;                                                \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&t_, 0, x, y);                    \
        VU0_LQC2(4, &t_, 0);                                    \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

#define TRI_SCALE(d, x, s)                                      \
    {                                                           \
        cVec t_;                                                \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &t_, x);                           \
        VU0_VSCALE_XYZ_MEM(&t_, 0, s);                          \
        VU0_LQC2(4, &t_, 0);                                    \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

#define TRI_ADD(d, x, y)                                        \
    {                                                           \
        cVec t_;                                                \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &t_, x);                           \
        VU0_VADD_XYZ_IP(&t_, 0, y);                             \
        VU0_LQC2(4, &t_, 0);                                    \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

/* do { } while (0) rather than a bare block moves the register choice toward retail's: 268
 * instructions differ against 402 with the bare block (progress/nm_work/s1220c/t.sh, v2 and v1
 * in progress/nm_work/s1220c/135348/; the length, 498 words, is the same). */
#define TRI_OUT(out, r)                                         \
    do {                                                        \
        if ((out) != &(r)) {                                    \
            (out)->x = (r).x;                                   \
            (out)->y = (r).y;                                   \
            (out)->z = (r).z;                                   \
        }                                                       \
    } while (0)

/* Writes the point of triangle a, b, c closest to center into *out. It returns a when
 * center lies behind both edges at a (0x13552C), b behind both edges at b (0x1355EC), c
 * behind both edges at c (0x135630); the projection onto edge ab, bc or ca when center's
 * signed area against that edge is not positive and it projects inside it (0x1357A0,
 * 0x1358A8, 0x1359B0); and otherwise the barycentric point inside the triangle
 * (0x1359B4..0x135A98). */
__attribute__((section(".text.func_00135348")))
void func_00135348(cVec *out, cVec *center, cVec *a, cVec *b, cVec *c)
{
    float d1, d2, d3, d4, d5, d6;
    float va, vb, vc;

    cVec ab;
    TRI_SUB(ab, b, a);
    cVec ac;
    TRI_SUB(ac, c, a);
    cVec bc;
    TRI_SUB(bc, c, b);
    cVec m;
    CVEC_ZERO(m);
    {
        cVec r;
        TRI_SUB(r, center, a);
        d1 = sceVu0InnerProduct(&r, &ab);
    }
    {
        cVec r;
        TRI_SUB(r, center, b);
        cVec s;
        TRI_SUB(s, a, b);
        d3 = sceVu0InnerProduct(&r, &s);
    }
    {
        cVec r;
        TRI_SUB(r, center, a);
        d2 = sceVu0InnerProduct(&r, &ac);
    }
    {
        cVec r;
        TRI_SUB(r, center, c);
        cVec s;
        TRI_SUB(s, a, c);
        d4 = sceVu0InnerProduct(&r, &s);
    }
    if (d1 <= 0.0f && d2 <= 0.0f) {
        CVEC_PUT(out, *a);
        return;
    }
    {
        cVec r;
        TRI_SUB(r, center, b);
        d5 = sceVu0InnerProduct(&r, &bc);
    }
    {
        cVec r;
        TRI_SUB(r, center, c);
        cVec s;
        TRI_SUB(s, b, c);
        d6 = sceVu0InnerProduct(&r, &s);
    }
    if (d3 <= 0.0f && d5 <= 0.0f) {
        CVEC_PUT(out, *b);
        return;
    }
    if (d4 <= 0.0f && d6 <= 0.0f) {
        CVEC_PUT(out, *c);
        return;
    }
    cVec n;
    CVEC_ZERO(n);
    {
        cVec r;
        TRI_SUB(r, b, a);
        cVec s;
        TRI_SUB(s, c, a);
        sceVu0OuterProduct(&n, &r, &s);
    }
    {
        cVec r;
        TRI_SUB(r, a, center);
        cVec s;
        TRI_SUB(s, b, center);
        sceVu0OuterProduct(&m, &r, &s);
    }
    vc = sceVu0InnerProduct(&n, &m);
    if (vc <= 0.0f && d1 >= 0.0f && d3 >= 0.0f) {
        float t = d1 / (d1 + d3);
        {
            cVec r;
            TRI_SCALE(r, &ab, t);
            m.x = r.x;
            m.y = r.y;
            m.z = r.z;
        }
        {
            cVec r;
            TRI_ADD(r, a, &m);
            TRI_OUT(out, r);
        }
        return;
    }
    {
        cVec r;
        TRI_SUB(r, b, center);
        cVec s;
        TRI_SUB(s, c, center);
        sceVu0OuterProduct(&m, &r, &s);
    }
    va = sceVu0InnerProduct(&n, &m);
    if (va <= 0.0f && d5 >= 0.0f && d6 >= 0.0f) {
        float t = d5 / (d5 + d6);
        {
            cVec r;
            TRI_SCALE(r, &bc, t);
            m.x = r.x;
            m.y = r.y;
            m.z = r.z;
        }
        {
            cVec r;
            TRI_ADD(r, b, &m);
            TRI_OUT(out, r);
        }
        return;
    }
    {
        cVec r;
        TRI_SUB(r, c, center);
        cVec s;
        TRI_SUB(s, a, center);
        sceVu0OuterProduct(&m, &r, &s);
    }
    vb = sceVu0InnerProduct(&n, &m);
    if (vb <= 0.0f && d2 >= 0.0f && d4 >= 0.0f) {
        float t = d2 / (d2 + d4);
        {
            cVec r;
            TRI_SCALE(r, &ac, t);
            m.x = r.x;
            m.y = r.y;
            m.z = r.z;
        }
        {
            cVec r;
            TRI_ADD(r, a, &m);
            TRI_OUT(out, r);
        }
        return;
    }
    {
        float s = va + vb + vc;
        float v = va / s;
        float w = vb / s;
        float u = 1.0f - v - w;
        cVec r;
        cVec rab;
        cVec ra;
        TRI_SCALE(ra, a, v);
        cVec rb;
        TRI_SCALE(rb, b, w);
        TRI_ADD(rab, &ra, &rb);
        cVec rc;
        TRI_SCALE(rc, c, u);
        TRI_ADD(r, &rab, &rc);
        TRI_OUT(out, r);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00135348);
#endif

}
