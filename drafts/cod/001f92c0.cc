/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * C++ for the slot order: retail normalizes the second edge and the normal through one slot
 * (zeroed at 0x1F95FC, 0x1F9620, 0x1F96CC, all 0x180); as C, with e2 and b in a nested block,
 * they get 0x190 and 0x1A0 (350 for 351 instructions).
 * func_001F92C0: 348 for 351 instructions. Retail builds each face's quad with an up-counting
 * loop (slti at 0x1F956C) where this build counts down, keeps the face number and its table
 * offset on the stack (0x198, 0x1B0) where this build keeps the offset in s8, and keeps a
 * second copy of &seg[j].to in s2 (0x1F9744). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

/* src/cod/001365b8.c:162; no header declares it. */
extern int HitProbe_probeHitPoint(void *a0, void *a1, void *shape, void *a3, float *out);
extern int D_0042C380[6][4];

typedef struct HitBox {
    float x, y, z;
    float hx, hy, hz;
} HitBox;

typedef struct HitSeg {
    cVec from;
    cVec to;
} HitSeg;

/* Tests n segments against the six faces of a box moved by m. It transforms the box centre
 * (0x1F9340) and its eight corners (loop 0x1F9498..0x1F94DC), then for each face
 * (loop 0x1F9520..0x1F97F4) copies its four corners by D_0042C380's indices (0x1F9538), takes
 * the unit normal of two edges (0x1F95A4, 0x1F9624, 0x1F96D0), and probes each segment
 * (0x1F9758). A probe that hits (beqz at 0x1F9760) with a segment running against the normal
 * (bc1t at 0x1F97B8) returns 1; a miss or a segment along the normal tries the next one.
 * With no segments (blez at 0x1F9728) a face is skipped. Returns 0 after the last face
 * (0x1F97FC). The centre and corner copies keep CVEC_ASSIGN's self-check (0x1F9354, 0x1F94B8).
 * HitBox and HitSeg are this file's views: the box's centre and half-sizes are read at 0x0..0x14,
 * the segments' ends at 0x0 and 0x10 with stride 0x20 (0x1F973C, 0x1F97C8). */
__attribute__((section(".text.func_001F92C0")))
int func_001F92C0(HitBox *box, float (*m)[4], HitSeg *seg, int n)
{
    cVec c;
    cVec r;
    cVec t;
    float m2[4][4];
    cVec corner[8];
    cVec quad[4];
    cVec *p;
    unsigned int i;
    int f;
    int k;
    int j;

    CVEC_INIT_XYZ(c, box->x, box->y, box->z);
    CVEC_COPY(t, &c);
    cVec_applyMatrix(&t, m);
    CVEC_COPY(r, &t);
    CVEC_ASSIGN(c, &r);
    sceVu0CopyVector(m2[0], m[0]);
    sceVu0CopyVector(m2[1], m[1]);
    sceVu0CopyVector(m2[2], m[2]);
    sceVu0CopyVector(m2[3], &c);
    CVEC_INIT_XYZ(corner[0], -box->hx, box->hy, -box->hz);
    CVEC_INIT_XYZ(corner[1], box->hx, box->hy, -box->hz);
    CVEC_INIT_XYZ(corner[2], -box->hx, box->hy, box->hz);
    CVEC_INIT_XYZ(corner[3], box->hx, box->hy, box->hz);
    CVEC_INIT_XYZ(corner[4], -box->hx, -box->hy, -box->hz);
    CVEC_INIT_XYZ(corner[5], box->hx, -box->hy, -box->hz);
    CVEC_INIT_XYZ(corner[6], -box->hx, -box->hy, box->hz);
    CVEC_INIT_XYZ(corner[7], box->hx, -box->hy, box->hz);
    p = corner;
    for (i = 0; i < 8; i++) {
        CVEC_COPY(t, p);
        cVec_applyMatrix(&t, m2);
        CVEC_COPY(r, &t);
        CVEC_ASSIGN(*p, &r);
        p++;
    }
    p = quad;
    k = 3;
    do {
        cVec_zero(p);
        p++;
    } while (--k != -1);
    CVEC_ZERO(r);
    for (f = 0; f < 6; f++) {
        for (k = 0; k < 4; k++) {
            CVEC_ASSIGN(quad[k], &corner[D_0042C380[f][k]]);
        }
        {
            cVec nrm;
            cVec e1;
            cVec a;

            {
                cVec o;

                VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &quad[0], &quad[1]);
                CVEC_COPY(a, &o);
            }
            {
                cVec u;

                cVec_unitOf(&u, &a);
                CVEC_COPY(e1, &u);
            }
            cVec e2;
            cVec b;

            {
                cVec o;

                VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &quad[2], &quad[1]);
                CVEC_COPY(b, &o);
            }
            {
                cVec u;

                cVec_unitOf(&u, &b);
                CVEC_COPY(e2, &u);
            }
            nrm.x = e1.y * e2.z - e1.z * e2.y;
            nrm.y = e1.z * e2.x - e1.x * e2.z;
            nrm.z = e1.x * e2.y - e1.y * e2.x;
            nrm.w = 1.0f;
            {
                cVec u;

                cVec_unitOf(&u, &nrm);
                CVEC_COPY(t, &u);
            }
        }
        for (j = 0; j < n; j++) {
            if (HitProbe_probeHitPoint(&seg[j].from, &seg[j].to, quad, &t, &r.x) != 0) {
                cVec d;

                {
                    cVec o;

                    VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &seg[j].to, &seg[j].from);
                    CVEC_COPY(d, &o);
                }
                if (d.x * t.x + d.y * t.y + d.z * t.z < 0.0f)
                    return 1;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_001F92C0);
#endif

}
