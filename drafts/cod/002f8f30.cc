/* sn-2.95.3-136 */
/* func_002F8F30: the draw of an esp ring, slot 5 of its method table D_0044F7D0 (the word at
 * D_0044F7FC, asm/data/cod/31B580.rodata.s:240780), called by TransEsp (jalr at 0x2FB478).
 * Nothing is drawn while flags has FXTRAIL_HIDDEN (0x2F8F84), or while the owner has flag bit 2
 * and flags bit 7 is clear (0x2F8FAC). Otherwise it fills buf0 or buf1 by frame parity
 * (0x2F900C): the head's registers (0x2F9058..0x2F9158), the colour times 128 clamped to
 * 0..255 (0x2F918C..0x2F9274), its alpha scaled by the owner's alpha and three fades (0x2F92EC)
 * or by fadeLen and fadePos (0x2F92F8), and the texture cell from frame, cols and rows
 * (0x2F93B8..0x2F9454), flipped by FXTRAIL_FLIP_A and FXTRAIL_FLIP_B (0x2F9450, 0x2F9468).
 * When lift is nonzero, v moves by lift along the unit vector from the camera's eye to v
 * (0x2F94F4..0x2F95B8). Each of stripNum rows of unk30C cells becomes six vertices from the
 * points m, m + 9, m + 1 and m + 10 (0x2F9648..0x2F9C04), all six set to XYZ3 when a corner is
 * behind the camera or off screen (0x2F9BA8). The packet ends with ZBUF and FRAME writes and
 * goes to func_002FF748 (0x2F9C88).
 * C++ so iv reuses the lift block's slot at 0x70 (C keeps that slot and puts iv at 0x80).
 * Still differs: retail keeps self in s3 and the texture id in s2 (here s2 and s3); retail
 * spills eight loop values at 0xA8..0xC4 and its frame is 0x1A0 (0x190 here); and retail keeps
 * k1 as its own counter (0x2F9640, 0x2F9BF0) where this body folds it into k. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/gsPacket.h"
#include "godhand/cFxTrail.h"
#include "godhand/sceVu0.h"

/* (char *), (long *), (int *): the packet is raw GS words at byte offsets
 * (0x2F9058..0x2F9178). */
#define PK64(p, off)  (*(long *)((char *)(p) + (off)))
#define PK32(p, off)  (*(int *)((char *)(p) + (off)))
/* (int), (long): cvt.w.s of each channel, masked and shifted into one 64-bit word
 * (0x2F9318..0x2F9374). */
#define RGBAQ(r, g, b, a) \
    ((long)((int)(r) & 0xFF) | ((long)((int)(g) & 0xFF) << 8) | ((long)((int)(b) & 0xFF) << 16) \
     | ((long)((int)(a) & 0xFF) << 24) | ((long)0x3F800000 << 32))

typedef struct TexBuf {
    long buf[2];
} TexBuf;
extern TexBuf D_004A4128[];
extern char D_004664A0[];
/* One factor per corner (0x2F9758, 0x2F988C, 0x2F9A08, 0x2F9B90). */
extern float D_0061B7A8[4];

typedef struct ScreenPos {
    int x, y, z, w;
} __attribute__((aligned(16))) ScreenPos;

/* One vertex as two GIF A+D writes: ST, then XYZ2 or XYZ3 (0x2F9740..0x2F9770). */
typedef struct EspVtx {
    float s, t;                         /* 0x00 */
    long stReg;                         /* 0x08 2, ST */
    long xyz;                           /* 0x10 */
    long xyzReg;                        /* 0x18 5, XYZ2; 0xD, XYZ3 when the cell is clipped */
} EspVtx;

/* An esp ring, seen from its draw (drafts/cod/002f7e30.c lays out its setup's fields). */
typedef struct espRing {
    cNode base;                         /* 0x000 */
    char unkF4[0x110 - 0xF4];
    FxTrailParam *param;                /* 0x110 */
    FxTrailOwner *owner;                /* 0x114 */
    int texArg;                         /* 0x118 */
    int flags;                          /* 0x11C */
    char unk120[0x188 - 0x120];
    FxTrailColor color;                 /* 0x188 */
    char unk198[0x244 - 0x198];
    signed char frame;                  /* 0x244 */
    unsigned char cols;                 /* 0x245 */
    unsigned char rows;                 /* 0x246 */
    char unk247[0x24C - 0x247];
    unsigned char fadeLen;              /* 0x24C */
    unsigned char fadePos;              /* 0x24D */
    char unk24E[0x254 - 0x24E];
    float lift;                         /* 0x254 */
    char unk258[0x2BC - 0x258];
    cVec *strip;                        /* 0x2BC */
    char unk2C0[0x300 - 0x2C0];
    int segNum;                         /* 0x300 */
    int unk304;                         /* 0x304 */
    int unk308;                         /* 0x308 */
    unsigned int unk30C;                /* 0x30C */
    unsigned int stripNum;              /* 0x310 */
    char unk314[0x364 - 0x314];
    char *buf0;                         /* 0x364 */
    char *buf1;                         /* 0x368 */
} espRing;

extern void func_003002B0(void *self, void *pk);
extern int func_00151398(void *mgr, int arg, int lod);
extern long func_00151368(void *mgr, int id);
extern void MtxCopy(void *dst, void *src);
extern void *StoreVecFromFieldB0_2B6160(cVec *dst, void *obj);
extern void sceVu0FTOI4Vector(void *v0, void *v1);
extern void func_002D5080(void *tex, int *w, int *h);
extern void func_002FF748(void *self, int depth, void *pk, int arg);

static inline GameWork *game(void)
{
    return &D_007474A0;
}

/* bit |= when p lies behind the camera or outside the screen with a margin. */
#define CLIP(p, bit)                                                                    \
    {                                                                                   \
        int x_ = (p).x >> 4;                                                            \
        int y_ = (p).y >> 4;                                                            \
                                                                                        \
        if ((p).z < 0 || x_ < 0x400 - D_003C1180 / 2                                    \
            || D_003C1180 - D_003C1180 / 2 + 0xC00 < x_                                 \
            || y_ < D_00586B80 - 0x400 || D_00586B80 + D_003C118C + 0x400 < y_)         \
            flag |= (bit);                                                              \
    }

/* Vertex h of record n: the records follow the 0x10-byte GIF tag at s (0x2F9740, 0x2F9880). */
#define VTX(n, h) (((EspVtx *)(s + 0x10))[(n) * 2 + (h)])
/* (long): XYZ2/XYZ3 data, z shifted as a 64-bit value (dsra at 0x2F973C). */
#define XYZ(p) ((long)(p).x | ((long)(p).y << 16) | (((long)(p).z >> 4) << 32))

__attribute__((section(".text.func_002F8F30")))
void func_002F8F30(espRing *self)
{
    FxTrailColor col;
    float fade, lo, hi;
    float fw, fh, u0, v0, u1, v1;
    int n, sz0, sz1, texId, q, k, k1;
    unsigned int i, j;
    int m;
    int flag;
    char *pk, *g, *s;
    cVec *o;
    int texW, texH;
    unsigned long f = self->flags;

    if (f & FXTRAIL_HIDDEN)
        return;
    if (self->owner != 0 && (self->owner->flags & 2) && ((f >> 7) & 1) == 0)
        return;
    fade = 1.0f;
    if (self->fadeLen != 0)
        /* (float): cvt.s.w at 0x2F8FD4 and 0x2F8FE4. */
        fade = (float)(self->fadeLen - self->fadePos) / (float)self->fadeLen;
    n = self->unk304 << 5;
    sz1 = n + 0x30;
    sz0 = n + 0xC0;
    if (game()->frame & 1)
        pk = self->buf0;
    else
        pk = self->buf1;
    {
        /* (unsigned int): the quadword count shifts logically (srl at 0x2F9028) and goes into
         * the tag zero-extended (dsll32, dsrl32 at 0x2F9040). */
        unsigned int qw = ((unsigned int)sz0 >> 4) - 1;
        PK64(pk, 0) = (unsigned long)(unsigned int)(qw | 0x10000000);
        g = pk + 0x10;
        PK32(pk, 0xC) = qw | 0x50000000;
    }
    PK64(pk, 0x10) = (0x8152L << 45) | 0x8007;
    PK32(pk, 8) = 0;
    PK32(g, 8) = 0xE;
    PK32(g, 0xC) = 0;
    if (self->flags & 0x1000)
        PK64(g, 0x10) = 0x3000C;
    else
        PK64(g, 0x10) = 0x5000C;
    PK64(g, 0x18) = 0x47;
    func_003002B0(self, g + 0x20);
    PK64(g, 0x30) = 0;
    PK64(g, 0x38) = 8;
    texId = func_00151398(D_004664A0, self->texArg, 1);
    PK64(g, 0x40) = func_00151368(D_004664A0, texId);
    PK64(g, 0x48) = 6;
    if (self->param->flags & 0x1000)
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | 0x70;
    else
        PK64(g, 0x70) = ((long)(D_003C1180 / 64) << 16) | (0xFF00L << 48) | 0x70;
    PK64(g, 0x78) = 0x4C;
    {
        FxTrailColor t = self->color;

        t.r *= 128.0f;
        t.g *= 128.0f;
        t.b *= 128.0f;
        t.a *= 128.0f;
        col = t;
    }
    lo = 0.0f;
    hi = 255.0f;
    if (col.r < lo) col.r = lo;
    if (col.g < lo) col.g = lo;
    if (col.b < lo) col.b = lo;
    if (col.a < lo) col.a = lo;
    if (col.r > hi) col.r = hi;
    if (col.g > hi) col.g = hi;
    if (col.b > hi) col.b = hi;
    if (col.a > hi) col.a = hi;
    /* (unsigned long)(unsigned char): retail reads the low byte alone and shifts it as a
     * 64-bit value (lbu, dsrl at 0x2F9284). */
    if (self->owner && ((unsigned long)(unsigned char)self->flags >> 7) == 0) {
        FxTrailOwner *ow = self->owner;
        /* (float): the fades are bytes (cvt.s.w at 0x2F92A4..0x2F92C4). */
        col.a *= ow->alpha * ((float)ow->fadeA / 255.0f) * ((float)ow->fadeB / 255.0f)
               * ((float)ow->fadeC / 255.0f);
    } else {
        col.a *= fade;
    }
    {
    cVec v;
    float mtx[4][4];
    cVec out;

    PK64(g, 0x50) = RGBAQ(col.r, col.g, col.b, col.a);
    PK64(g, 0x58) = 1;
    PK64(g, 0x60) = (0x8500L << 17) | 0xF8;
    PK64(g, 0x68) = 0x4E;
    func_002D5080(&D_004A4128[texId].buf[game()->frame & 1], &texW, &texH);
    /* (float): the cell size and position come from ints (cvt.s.w at 0x2F93E0..0x2F9448). */
    fw = (float)(texW / self->cols) / (float)texW;
    fh = (float)(texH / self->rows) / (float)texH;
    u0 = (float)(self->frame % self->cols) * fw;
    v0 = (float)(self->frame / self->cols) * fh;
    if (self->flags & FXTRAIL_FLIP_A) {
        u0 += fw;
        fw = -fw;
    }
    if (self->flags & FXTRAIL_FLIP_B) {
        v0 += fh;
        fh = -fh;
    }
    s = pk + 0x90;
    /* (unsigned int): as the head's tag (srl at 0x2F946C, dsll32 and dsrl32 at 0x2F948C). */
    PK64(pk, 0x90) = (unsigned long)(unsigned int)((((unsigned int)sz1 >> 4) - 1) | 0x8000)
                   | (0x816EL << 45);
    PK32(s, 8) = 0xE;
    PK32(s, 0xC) = 0;
    MtxCopy(mtx, D_005CAFF0);
    StoreVecFromFieldB0_2B6160(&v, self);
    o = &out;
    if (self->lift != 0.0f) {
        cVec a, b, c;
        cVec *pa = &a;
        cVec *pb = &b;
        float len;

        VU0_ZERO_VSUB_XYZ_MEM(&a, 0, &v, &D_005CAFF0->eye);
        CVEC_COPY(out, pa);
        CVEC_ZERO(c);
        len = Tramp_001F7DF8_00101E28(o);
        if (len > 0.0f) {
            float inv = 1.0f / len;

            c.x = out.x * inv;
            c.y = out.y * inv;
            c.z = out.z * inv;
            c.w = out.w;
        }
        CVEC_COPY(b, &c);
        CVEC_COPY(c, pb);
        CVEC_MUL_SCALAR(c, self->lift);
        CVEC_COPY(a, &c);
        CVEC_ADD_TO(v, pa);
    }
    sceVu0ApplyMatrix(o, mtx, &v);
    {
        float w = out.w;

        if (w < 1.0f)
            w = 1.0f;
        /* (int): cvt.w.s at 0x2F95E8. */
        q = (int)w;
    }
    CVEC_ZERO(v);
    {
    ScreenPos iv;

    k = 0;
    for (i = 0; i < self->stripNum; i++) {
        k1 = k + 1;
        m = i * self->segNum;
        for (j = 0; j < self->unk30C; j++) {
            CVEC_ASSIGN(v, self->strip + m);
            flag = 0;
            sceVu0ApplyMatrix(o, mtx, &v);
            sceVu0DivVector(o, o, out.w);
            sceVu0FTOI4Vector(&iv, o);
            CLIP(iv, 2);
            VTX(k, 0).xyzReg = 5;
            VTX(k, 0).xyz = XYZ(iv);
            VTX(k, 0).s = u0 * D_0061B7A8[0];
            VTX(k, 0).stReg = 2;
            VTX(k, 0).t = v0 * D_0061B7A8[0];
            CVEC_ASSIGN(v, self->strip + m + 9);
            sceVu0ApplyMatrix(o, mtx, &v);
            sceVu0DivVector(o, o, out.w);
            sceVu0FTOI4Vector(&iv, o);
            CLIP(iv, 4);
            v1 = v0 + fh;
            VTX(k, 1).xyzReg = 5;
            VTX(k, 1).xyz = XYZ(iv);
            VTX(k, 1).s = u0 * D_0061B7A8[2];
            VTX(k, 1).stReg = 2;
            VTX(k, 1).t = v1 * D_0061B7A8[2];
            VTX(k + 1, 1).xyzReg = 5;
            VTX(k + 1, 1).xyz = XYZ(iv);
            VTX(k + 1, 1).s = u0 * D_0061B7A8[2];
            VTX(k + 1, 1).stReg = 2;
            VTX(k + 1, 1).t = v1 * D_0061B7A8[2];
            CVEC_ASSIGN(v, self->strip + m + 1);
            sceVu0ApplyMatrix(o, mtx, &v);
            sceVu0DivVector(o, o, out.w);
            sceVu0FTOI4Vector(&iv, o);
            CLIP(iv, 8);
            u1 = u0 + fw;
            VTX(k1, 0).xyzReg = 5;
            VTX(k1, 0).xyz = XYZ(iv);
            VTX(k1, 0).s = u1 * D_0061B7A8[1];
            VTX(k1, 0).stReg = 2;
            VTX(k1, 0).t = v0 * D_0061B7A8[1];
            VTX(k + 2, 0).xyzReg = 5;
            VTX(k + 2, 0).xyz = XYZ(iv);
            VTX(k + 2, 0).s = u1 * D_0061B7A8[1];
            VTX(k + 2, 0).stReg = 2;
            VTX(k + 2, 0).t = v0 * D_0061B7A8[1];
            CVEC_ASSIGN(v, self->strip + m + 10);
            sceVu0ApplyMatrix(o, mtx, &v);
            sceVu0DivVector(o, o, out.w);
            sceVu0FTOI4Vector(&iv, o);
            CLIP(iv, 0x10);
            VTX(k + 2, 1).xyzReg = 5;
            VTX(k + 2, 1).xyz = XYZ(iv);
            VTX(k + 2, 1).s = u1 * D_0061B7A8[3];
            VTX(k + 2, 1).stReg = 2;
            VTX(k + 2, 1).t = v1 * D_0061B7A8[3];
            if (flag != 0) {
                VTX(k, 0).xyzReg = 0xD;
                VTX(k, 1).xyzReg = 0xD;
                VTX(k1, 1).xyzReg = 0xD;
                VTX(k1, 0).xyzReg = 0xD;
                VTX(k + 2, 1).xyzReg = 0xD;
                VTX(k + 2, 0).xyzReg = 0xD;
            }
            m++;
            k1 += 3;
            k += 3;
        }
    }
    {
        char *e = s + 0x10 + k * 0x40;

        PK64(e, 0) = 0x0A0000F8;
        PK64(e, 8) = 0x4E;
        PK64(e, 0x18) = 0x4C;
        PK64(e, 0x10) = ((long)(D_003C1180 / 64) << 16) | 0x70;
    }
    func_002FF748(self, q, pk, 0);
    }
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_002F8F30);
#endif

}
