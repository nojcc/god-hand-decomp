/* sn-2.95.3-136 */
/* func_002E4280: slot 2 of the method table D_0044E300 (31B580.rodata.s:238875), the table
 * func_002E3480 stores at 0xF0 (src/cod/002e3480.c:18). It builds a band of vertices between
 * two child parts of the owner at 0x114.
 * - Calls func_002FBED0 (0x2E42AC) and returns when owner is 0 (0x2E42B8).
 * - side (0x32C) 1 takes children 13 and 14; 0 and any other value take 7 and 8
 *   (0x2E42D0..0x2E445C). d is the second point minus the first (0x2E4470); h and len are
 *   its x-z and full lengths (0x2E44A8, 0x2E44C4).
 * - Copies ptNum points from base to pts (0x2E44E0), sets z = len on the second half
 *   (0x2E4504..0x2E4520), and turns every point by a matrix pitched by -atan2(d.y, h),
 *   yawed by atan2(d.x, d.z) and moved to the first point (0x2E4528..0x2E45C4).
 * - When rows (0x308) >= 2 (0x2E45CC), does the same for the next ptNum points, from the
 *   second point to an offset of -0.05 (side 0) or +0.05 (side 1) on x through child 10's
 *   or child 16's matrix (0x2E45D8..0x2E48C8).
 * - Stores the two points and that offset in base[0x24..0x26] (0x2E48D0..0x2E4B58), then
 *   for each of quads (0x320) by cols (0x31C) writes two triangles, offs corners 0 1 2
 *   and 1 2 3 plus base[0x24 + row], into verts (0x2E4B5C..0x2E4E34); the rows pick their
 *   offs block through {0, 1, 2} at D_0044E2F0 (0x2E4B60).
 * What differs from retail: retail copies each child pointer to another register before
 *   reading its position and loads 1.0 first (0x2E4304..0x2E430C, ten times); ours reads
 *   through the first register and loads 1.0 last. Retail keeps &m[3] in s4 and &off in
 *   s5 (0x2E44F0, 0x2E4500) and rebuilds &m and &off for sceVu0ApplyMatrix (0x2E45A4,
 *   0x2E4738); ours swaps s4 and s5 and passes s2 and s4. Retail adds the scaled index
 *   before the pointer (0x2E47DC, 0x2E4BE4); ours adds the pointer first. The record is
 *   local until the function matches. */
#ifdef NON_MATCHING
#include "include_asm.h"
#include "godhand/cOmBase.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"
#include "godhand/criStm.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"
#include "godhand/vecInline.h"

extern void func_002FBED0(void *self);

/* The band node; field names are ours. */
typedef struct FxBand {
    char unk000[0x114];
    cOmBase *owner;                     /* 0x114 */
    char unk118[0x2BC - 0x118];
    cVec *pts;                          /* 0x2BC */
    cVec *verts;                        /* 0x2C0 */
    char unk2C4[0x2F8 - 0x2C4];
    unsigned int ptNum;                 /* 0x2F8 */
    char unk2FC[0x308 - 0x2FC];
    unsigned int rows;                  /* 0x308 */
    cVec *base;                         /* 0x30C */
    char unk310[0x31C - 0x310];
    unsigned int cols;                  /* 0x31C */
    unsigned int quads;                 /* 0x320 */
    cVec *offs;                         /* 0x324 */
    char unk328[4];
    int side;                           /* 0x32C */
} FxBand;

/* The offs block of each row. */
typedef struct BandCorners {
    int i[3];
} BandCorners;

extern const BandCorners D_0044E2F0;

/* The frame, in retail's stack order: the dead child counts share 0x70 and 0x90 with the
 * vectors built there (0x2E42F0, 0x2E45FC), and 0x90 holds the corners at the end
 * (0x2E4B74). */
typedef struct BandFrame {
    cVec from;                          /* 0x00 */
    cVec to;                            /* 0x10 */
    float m[4][4];                      /* 0x20 */
    cVec off;                           /* 0x60 */
    union {
        int count;
        cVec v;
    } a;                                /* 0x70 */
    cVec p;                             /* 0x80 */
    union {
        int count;
        cVec v;
        BandCorners corner;
    } b;                                /* 0x90 */
    cVec ret;                           /* 0xA0 */
    cVec tmp;                           /* 0xB0 */
} BandFrame;

/* *dst = *a + *b; (operator+ into tmp, copied to ret, then operator=, xyz only) */
#define BAND_VERT(fr, dst, a, b)                                \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &(fr)->tmp, 0);                         \
        VU0_VADD_XYZ_IP(&(fr)->tmp, 0, b_);                     \
        VU0_LQC2(4, &(fr)->tmp, 0);                             \
        VU0_SQC2_MEM(4, &(fr)->ret, 0);                         \
        cVec_copy3(dst, &(fr)->ret);                            \
    }

__attribute__((section(".text.func_002E4280")))
void func_002E4280(FxBand *self)
{
    BandFrame f;
    cOmBase *c;
    cVec *v;
    cVec *d;
    float h, len;
    unsigned int i, j, src, dst;

    func_002FBED0(self);
    if (self->owner == 0)
        return;
    VU0_SQC2_VF0_MEM(&f.from, 0);
    VU0_SQC2_VF0_MEM(&f.to, 0);
    VU0_SQC2_VF0_MEM(&f.off, 0);
    switch (self->side) {
    case 0:
    default:
        c = cOmBase_childAt(self->owner, &f.a.count, 7);
        vec4_set_point(&f.p.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.p;
        if (&f.from != v) {
            f.from.x = f.p.x;
            f.from.y = f.p.y;
            f.from.z = f.p.z;
        }
        c = cOmBase_childAt(self->owner, &f.a.count, 8);
        vec4_set_point(&f.a.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.a.v;
        break;
    case 1:
        c = cOmBase_childAt(self->owner, &f.a.count, 13);
        vec4_set_point(&f.a.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.a.v;
        if (&f.from != v) {
            f.from.x = f.a.v.x;
            f.from.y = f.a.v.y;
            f.from.z = f.a.v.z;
        }
        c = cOmBase_childAt(self->owner, &f.a.count, 14);
        vec4_set_point(&f.a.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.a.v;
        break;
    }
    f.to.x = f.a.v.x;
    f.to.y = f.a.v.y;
    f.to.z = f.a.v.z;
    VU0_ZERO_VSUB_XYZ_MEM(&f.b.v, 0, &f.to, &f.from);
    VU0_LQC2(4, &f.b.v, 0);
    VU0_SQC2_MEM(4, &f.a.v, 0);
    FPU_SQRT_S(h, f.a.v.x * f.a.v.x + f.a.v.z * f.a.v.z);
    FPU_SQRT_S(len, f.a.v.x * f.a.v.x + f.a.v.y * f.a.v.y + f.a.v.z * f.a.v.z);
    func_003A5148(self->pts, self->base, (self->ptNum << 7) >> 3);
    for (i = self->ptNum >> 1; i < self->ptNum; i++)
        self->pts[i].z = len;
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2(4, f.m, 0x30);
    VU0_SQC2(5, f.m, 0x20);
    VU0_SQC2(6, f.m, 0x10);
    VU0_SQC2(7, f.m, 0x0);
    func_0030A700(f.m, f.m, -capVu0Atan2(f.a.v.y, h));
    sceVu0RotMatrixY(f.m, f.m, capVu0Atan2(f.a.v.x, f.a.v.z));
    sceVu0CopyVector(f.m[3], &f.from);
    for (i = 0; i < self->ptNum; i++)
        sceVu0ApplyMatrix(&self->pts[i], f.m, &self->pts[i]);

    if (self->rows >= 2) {
        switch (self->side) {
        case 0:
        default:
            c = cOmBase_childAt(self->owner, &f.b.count, 8);
            vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
            v = &f.b.v;
            if (&f.from != v) {
                f.from.x = f.b.v.x;
                f.from.y = f.b.v.y;
                f.from.z = f.b.v.z;
            }
            f.off.x = -0.05f;
            f.off.y = 0.0f;
            f.off.z = 0.0f;
            c = cOmBase_childAt(self->owner, &f.b.count, 10);
            break;
        case 1:
            c = cOmBase_childAt(self->owner, &f.b.count, 14);
            vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
            v = &f.b.v;
            if (&f.from != v) {
                f.from.x = f.b.v.x;
                f.from.y = f.b.v.y;
                f.from.z = f.b.v.z;
            }
            f.off.x = 0.05f;
            f.off.y = 0.0f;
            f.off.z = 0.0f;
            c = cOmBase_childAt(self->owner, &f.b.count, 16);
            break;
        }
        sceVu0ApplyMatrix(&f.off, c->mtx, &f.off);
        f.to.x = f.off.x;
        f.to.y = f.off.y;
        f.to.z = f.off.z;
        VU0_ZERO_VSUB_XYZ_MEM(&f.ret, 0, &f.to, &f.from);
        VU0_LQC2(4, &f.ret, 0);
        VU0_SQC2_MEM(4, &f.b.v, 0);
        f.a.v.x = f.b.v.x;
        f.a.v.y = f.b.v.y;
        f.a.v.z = f.b.v.z;
        FPU_SQRT_S(h, f.a.v.x * f.a.v.x + f.a.v.z * f.a.v.z);
        FPU_SQRT_S(len, f.a.v.x * f.a.v.x + f.a.v.y * f.a.v.y + f.a.v.z * f.a.v.z);
        func_003A5148(&self->pts[self->ptNum], &self->base[self->ptNum],
                      (self->ptNum << 7) >> 3);
        for (i = self->ptNum >> 1; i < self->ptNum; i++)
            self->pts[i + self->ptNum].z = len;
        VU0_VMOVE_XYZW(4, 0);
        VU0_VMR32_XYZW(5, 4);
        VU0_VMR32_XYZW(6, 5);
        VU0_VMR32_XYZW(7, 6);
        VU0_SQC2(4, f.m, 0x30);
        VU0_SQC2(5, f.m, 0x20);
        VU0_SQC2(6, f.m, 0x10);
        VU0_SQC2(7, f.m, 0x0);
        func_0030A700(f.m, f.m, -capVu0Atan2(f.a.v.y, h));
        sceVu0RotMatrixY(f.m, f.m, capVu0Atan2(f.a.v.x, f.a.v.z));
        sceVu0CopyVector(f.m[3], &f.from);
        for (i = 0; i < self->ptNum; i++)
            sceVu0ApplyMatrix(&self->pts[i + self->ptNum], f.m,
                              &self->pts[i + self->ptNum]);
    }

    switch (self->side) {
    case 0:
    default:
        c = cOmBase_childAt(self->owner, &f.b.count, 7);
        vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.b.v;
        d = &self->base[0x24];
        if (d != v) {
            d->x = f.b.v.x;
            d->y = f.b.v.y;
            d->z = f.b.v.z;
        }
        c = cOmBase_childAt(self->owner, &f.b.count, 8);
        vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.b.v;
        d = &self->base[0x25];
        if (d != v) {
            d->x = f.b.v.x;
            d->y = f.b.v.y;
            d->z = f.b.v.z;
        }
        f.off.x = -0.05f;
        f.off.y = 0.0f;
        f.off.z = 0.0f;
        c = cOmBase_childAt(self->owner, &f.b.count, 10);
        break;
    case 1:
        c = cOmBase_childAt(self->owner, &f.b.count, 13);
        vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.b.v;
        d = &self->base[0x24];
        if (d != v) {
            d->x = f.b.v.x;
            d->y = f.b.v.y;
            d->z = f.b.v.z;
        }
        c = cOmBase_childAt(self->owner, &f.b.count, 14);
        vec4_set_point(&f.b.v.x, c->mtx[12], c->mtx[13], c->mtx[14]);
        v = &f.b.v;
        d = &self->base[0x25];
        if (d != v) {
            d->x = f.b.v.x;
            d->y = f.b.v.y;
            d->z = f.b.v.z;
        }
        f.off.x = 0.05f;
        f.off.y = 0.0f;
        f.off.z = 0.0f;
        c = cOmBase_childAt(self->owner, &f.b.count, 16);
        break;
    }
    sceVu0ApplyMatrix(&f.off, c->mtx, &f.off);
    d = &self->base[0x26];
    if (d != &f.off) {
        d->x = f.off.x;
        d->y = f.off.y;
        d->z = f.off.z;
    }

    f.b.corner = D_0044E2F0;
    for (j = 0; j < self->quads; j++) {
        dst = j * 6;
        dst = self->cols * dst;
        src = f.b.corner.i[j] * 4;
        src = self->cols * src;
        for (i = 0; i < self->cols; i++) {
            BAND_VERT(&f, &self->verts[dst] + 0, &self->offs[src] + 0, &self->base[j] + 0x24);
            BAND_VERT(&f, &self->verts[dst] + 1, &self->offs[src] + 1, &self->base[j] + 0x24);
            BAND_VERT(&f, &self->verts[dst] + 2, &self->offs[src] + 2, &self->base[j] + 0x24);
            BAND_VERT(&f, &self->verts[dst] + 3, &self->offs[src] + 1, &self->base[j] + 0x24);
            BAND_VERT(&f, &self->verts[dst] + 4, &self->offs[src] + 2, &self->base[j] + 0x24);
            BAND_VERT(&f, &self->verts[dst] + 5, &self->offs[src] + 3, &self->base[j] + 0x24);
            src += 4;
            dst += 6;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002E4280);
#endif
