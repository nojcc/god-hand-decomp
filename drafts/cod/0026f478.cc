/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING
 *
 * func_0026F478: the sway of enemies 0x250 and 0x251 (0x26F4B8), called from
 * func_00208BE0 (0x209BC0). For four part pairs, children 8 and 10, 14 and 16, 7 and 8,
 * 13 and 14 (0x26F4E8..0x26F514, 0x26F80C.., 0x26FB34.., 0x26FE34..), when both exist:
 * - rx is sin(-atan2(dy, sqrt(dx * dx + dz * dz))) * 0.03 of the second part less the
 *   first (0x26F5C8..0x26F608);
 * - ry is the clamped 2 * (dot(last delta, move) - 0.5) times -0.1 times how far the
 *   second part moved in xz (0x26F6F8..0x26F758), from the positions kept at
 *   0x18A0..0x1910, which are then updated (0x26F760, 0x26F798);
 * - func_00270160 gets rx and ry for joints 0..2, 3..5, 6 and 7 (0x26F7C4, 0x26FAEC,
 *   0x26FE14, 0x270114).
 * swayBias (0x1940) is then cleared (0x27011C).
 * Same length and frame as retail. Still differs: retail keeps sp+0x40 in fp and sets up
 * sp+0x30 and sp+0x60 before the first stores (0x26F544, 0x26F550), storing the first
 * vector's y and z by name; this build forms sp+0x60 after the subtract and stores
 * through the pointer; and some FP loads and multiplies are scheduled one slot apart.
 */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

/* The sway state after cEm00's atk[] (unk1898, cEm00.h:448); this view starts at atk. */
typedef struct cEmSwayWork {
    char unk1870[0x18A0 - 0x1870];
    cVec swayPos[8];                    /* 0x18A0 */
    float sway[8];                      /* 0x1920 */
    float swayBias;                     /* 0x1940 */
} cEmSwayWork;

/* (cEmSwayWork *): unk1898 is untyped; retail reads it at these offsets (0x26F5D0). */
#define SWAY(e) ((cEmSwayWork *)(e)->atk)

void func_00270160(cEm00 *self, unsigned int no, float a, float b);

/* cVec(x, y, z) from a part's world position (mtx[12..14]), its three arguments
 * read before the stores (0x26F530..0x26F560). */
#define PART_POS(v, p)                                                          \
    {                                                                           \
        float x_ = (p)->mtx[12];                                                \
        float y_ = (p)->mtx[13];                                                \
        float z_ = (p)->mtx[14];                                                \
                                                                                \
        CVEC_INIT_XYZ(v, x_, y_, z_);                                           \
    }

/* d = ret_; retail copies the return slot with no self-check (0x26F5B0). */
#define TAKE_RET(d)                                                             \
    {                                                                           \
        (d).x = ret_.x;                                                         \
        (d).y = ret_.y;                                                         \
        (d).z = ret_.z;                                                         \
    }

/* The pair's two parts; the count cGameObj_childAt stores lands at sp+0x10. */
#define FETCH(lo, hi, ilo, ihi)                                                 \
    {                                                                           \
        int frame[3];                                                           \
                                                                                \
        /* (cGameObj *): cEm00 starts with cGameObj's fields. */                \
        lo = cGameObj_childAt((cGameObj *)self, frame, ilo);                    \
        hi = cGameObj_childAt((cGameObj *)self, frame, ihi);                    \
    }

/* rx and ry for one pair: e is declared mid-block so it keeps sp+0x30 to the end
 * and the last two copies go to sp+0x40 (0x26F750), as in retail. */
#define SWAY_BODY(lo, hi, k, rx, ry)                                            \
    if (lo != 0 && hi != 0) {                                                   \
        cVec d;                                                                 \
        cVec *p0;                                                               \
        cVec *p1;                                                               \
        float c;                                                                \
                                                                                \
        CVEC_ZERO(d);                                                           \
        {                                                                       \
            cVec ret_;                                                          \
            cVec a;                                                             \
            cVec b;                                                             \
            cVec tmp_;                                                          \
                                                                                \
            PART_POS(a, hi);                                                    \
            PART_POS(b, lo);                                                    \
            CVEC_SUB(&a, &b);                                                   \
            TAKE_RET(d);                                                   \
        }                                                                       \
        {                                                                       \
            float s;                                                            \
                                                                                \
            FPU_SQRT_S(s, d.x * d.x + d.z * d.z);                               \
            rx = capVu0Sin(-capVu0Atan2(d.y, s)) * 0.03f;                       \
        }                                                                       \
        p0 = &SWAY(self)->swayPos[k];                                                 \
        p1 = &SWAY(self)->swayPos[(k) + 1];                                           \
        {                                                                       \
            cVec a;                                                             \
                                                                                \
            PART_POS(a, hi);                                                    \
            mag[0] = capVu0MagnitudeXZ(&a.x, &p0->x);                           \
        }                                                                       \
        {                                                                       \
            cVec a;                                                             \
                                                                                \
            PART_POS(a, lo);                                                    \
            mag[1] = capVu0MagnitudeXZ(&a.x, &p1->x);                           \
        }                                                                       \
        cVec e;                                                                 \
                                                                                \
        CVEC_ZERO(e);                                                           \
        {                                                                       \
            CVEC_TEMPS;                                                         \
                                                                                \
            CVEC_SUB(p0, p1);                                                   \
            TAKE_RET(d);                                                        \
        }                                                                       \
        {                                                                       \
            cVec ret_;                                                          \
            cVec a;                                                             \
            cVec tmp_;                                                          \
                                                                                \
            PART_POS(a, hi);                                                    \
            CVEC_SUB(&a, p0);                                                   \
            TAKE_RET(e);                                                        \
        }                                                                       \
        c = 2.0f * (d.x * e.x + d.y * e.y + d.z * e.z - 0.5f);                  \
        if (c > 1.0f)                                                           \
            c = 1.0f;                                                           \
        if (c < -1.0f)                                                          \
            c = -1.0f;                                                          \
        ry = -c * (mag[0] * 0.1f);                                              \
        {                                                                       \
            cVec a;                                                             \
                                                                                \
            PART_POS(a, hi);                                                    \
            CVEC_PUT(p0, a);                                                    \
        }                                                                       \
        {                                                                       \
            cVec a;                                                             \
                                                                                \
            PART_POS(a, lo);                                                    \
            CVEC_PUT(p1, a);                                                    \
        }                                                                       \
    }

__attribute__((section(".text.func_0026F478")))
void func_0026F478(cEm00 *self)
{
    float mag[2];
    float rx;
    float ry;

    /* retail tests 0x252 then 0x250 with slti (0x26F4B8, 0x26F4C0) */
    switch (self->emNo) {
    case 0x250:
    case 0x251:
        {
            rx = 0.0f;
            ry = 0.0f;
            /* Block 1's count slot (sp+0x10) stays in use, so d goes to sp+0x20
             * (0x26F52C); in the other three blocks d reuses sp+0x10. */
            int frame[3];
            cOmBase *lo = cGameObj_childAt((cGameObj *)self, frame, 8);
            cOmBase *hi = cGameObj_childAt((cGameObj *)self, frame, 10);

            SWAY_BODY(lo, hi, 0, rx, ry);
            func_00270160(self, 0, rx, ry);
            func_00270160(self, 1, rx, ry);
            func_00270160(self, 2, rx, ry);
        }
        {
            rx = 0.0f;
            ry = 0.0f;
            cOmBase *lo;
            cOmBase *hi;

            FETCH(lo, hi, 14, 16);
            SWAY_BODY(lo, hi, 2, rx, ry);
            func_00270160(self, 3, rx, ry);
            func_00270160(self, 4, rx, ry);
            func_00270160(self, 5, rx, ry);
        }
        {
            rx = 0.0f;
            ry = 0.0f;
            cOmBase *lo;
            cOmBase *hi;

            FETCH(lo, hi, 7, 8);
            SWAY_BODY(lo, hi, 4, rx, ry);
            func_00270160(self, 6, rx, ry);
        }
        {
            rx = 0.0f;
            ry = 0.0f;
            cOmBase *lo;
            cOmBase *hi;

            FETCH(lo, hi, 13, 14);
            SWAY_BODY(lo, hi, 6, rx, ry);
            func_00270160(self, 7, rx, ry);
        }
        SWAY(self)->swayBias = 0.0f;
        break;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_0026F478);
#endif

}
