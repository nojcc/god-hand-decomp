/* sn-2.95.3-136 (C++ unit, -fno-exceptions, as sn). NON_MATCHING func_001646C0: same length as
 * retail (173 words), 20 instructions off, all register choice: retail gives seg, &term and &prod
 * s0, s2 and s1 (0x164768, 0x1647CC, 0x16482C); here they get s2, s1 and s0. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cVec.h"
#include "godhand/libm.h"

/* A Hermite curve: num points, each with its tangent. */
typedef struct cHermiteCurve {
    cVec *point;                        /* 0x0 */
    cVec *tangent;                      /* 0x4 */
    int num;                            /* 0x8 */
} cHermiteCurve;

/* (0, 0, 0, 1). 002a9df8.c reads it as const float[4]; symbol_addrs and the data
 * split still size it as one word. */
extern cVec D_003BD880;

/* *ret = the curve c at t (segment int(t), Hermite blend of its two points and
 * tangents); D_003BD880 past the last point. Returns ret. */
__attribute__((section(".text.func_001646C0")))
cVec *func_001646C0(cVec *ret, cHermiteCurve *c, float t)
{
    cVec r;
    cVec term;
    cVec prod;
    cVec *termp;
    cVec *prodp;
    float k;
    unsigned char seg;
    int last;

    if ((float)(unsigned int)(c->num - 1) < t) {
        CVEC_COPY(*ret, &D_003BD880);
        return ret;
    }
    seg = (int)t;
    t -= seg;
    last = c->num - 1;
    if (seg == last) {
        seg = last - 1;
    }
    k = 2.0f * func_003A1F38(t, 3.0f) - func_003A1F38(t, 2.0f) * 3.0f + 1.0f;
    termp = &term;
    CVEC_COPY(term, &c->point[seg]);
    CVEC_MUL_SCALAR(term, k);
    CVEC_COPY(r, termp);
    k = func_003A1F38(t, 3.0f) * -2.0f + func_003A1F38(t, 2.0f) * 3.0f;
    prodp = &prod;
    CVEC_COPY(prod, &(c->point + seg)[1]);
    CVEC_MUL_SCALAR(prod, k);
    CVEC_COPY(term, prodp);
    CVEC_ADD_TO(r, termp);
    k = func_003A1F38(t, 3.0f) - 2.0f * func_003A1F38(t, 2.0f) + t;
    CVEC_COPY(prod, &c->tangent[seg]);
    CVEC_MUL_SCALAR(prod, k);
    CVEC_COPY(term, prodp);
    CVEC_ADD_TO(r, termp);
    k = func_003A1F38(t, 3.0f) - func_003A1F38(t, 2.0f);
    CVEC_COPY(prod, &(c->tangent + seg)[1]);
    CVEC_MUL_SCALAR(prod, k);
    CVEC_COPY(term, prodp);
    CVEC_ADD_TO(r, termp);
    CVEC_COPY(*ret, &r);
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatching", func_001646C0);
#endif

}
