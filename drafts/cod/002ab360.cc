/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * cIDBase_transPanel: the length (402 words), the frame (0x230) and every stack slot are
 * retail's. Register allocation differs: retail keeps &a in s2 for the whole body and reaches
 * quad[i] through it (0x2AB8C8), and spills tex to sp+0x170 (0x2AB3C0); this build keeps tex
 * in a saved register and spills &quad[0].w instead. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cIDBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/drawPrim.h"
#include "godhand/cScrSpriteDraw.h"

/* No header declares these two; __builtin_sqrtf calls sqrtf when sqrt.s gives a NaN. */
extern float sqrtf(float x);
extern float sceVu0InnerProduct(void *a, void *b);
extern cVec D_003BD880;

/* Vec v(fx, fy, fz); (x, y and z by name, w = 1 through this: retail's stores at
 * 0x2AB754..0x2AB76C and 0x2AB834..0x2AB860) */
#define VEC_SET3(v, fx, fy, fz)                                 \
    {                                                           \
        cVec *v_ = &(v);                                        \
                                                                \
        (v).x = (fx);                                           \
        (v).y = (fy);                                           \
        (v).z = (fz);                                           \
        v_->w = 1.0f;                                           \
    }

/* Gp_draw_polyFT4's cfg block: the mode word at 0x90 and the four uv floats at 0x94..0xA0
 * (0x2AB620, 0x2AB948..0x2AB958); 0x50 bytes, up to mtx at sp+0xE0. */
typedef struct IdPanelCfg {
    int n;
    float uv[4];
    char pad14[0x3C];
} IdPanelCfg;

/* Draw a panel entry as a camera-facing quad at the display's anchor vecA.
 * The texture is ent->tex, or cIDManager_getTexAddr's when that is 0 (0x2AB398..0x2AB3BC).
 * vecA goes through the camera's first matrix; behind the camera (z / w < 0) nothing is
 * drawn (0x2AB3F8..0x2AB418). When the dot of the view direction (target - eye) and
 * vecA - eye, over the view length, is below that length, the alpha byte is scaled by
 * that ratio over the length times 0.5 (0x2AB504..0x2AB5B4), after being cleared when the
 * dot is negative (0x2AB518..0x2AB534). ent->b89 picks the corner factors: 1 to 4 the
 * four tables at 0x2AB660, 0x2AB674, 0x2AB690 and 0x2AB6AC, anything else +-0.5
 * (0x2AB600..0x2AB6BC). The corners are the screen point (256 - drawX, 224 - drawY) plus
 * size times the factors, scaled by f40 and moved by vecB (0x2AB728..0x2AB830). Each corner
 * is turned by the inverse of the camera's matrix 5 without its translation and moved to
 * vecA (0x2AB89C..0x2AB908), then the quad goes to Gp_draw_polyFT4, whose packet gets
 * 0x5000D at 0x1A0 when there is one (0x2AB90C..0x2AB970). */
__attribute__((section(".text.cIDBase_transPanel")))
void cIDBase_transPanel(cIDBaseObj *self, cIDBaseEnt *ent)
{
    void *tex;
    cVec a;
    cVec b;
    float len;
    float d;

    tex = ent->tex;
    if (tex == 0)
        tex = cIDManager_getTexAddr(*D_003C2384, ent->b8A, ent->b8B + 1);
    CVEC_COPY(a, &D_003BD880);
    CVEC_COPY(b, &D_003BD880);
    sceVu0ApplyMatrix(&a, D_005CAFF0->mtx[0], self->vecA);
    if (a.z / a.w < 0.0f)
        return;
    /* The temporaries' block: p0 and p1 below reuse sp+0x30 and sp+0x40. */
    {
        CVEC_TEMPS;

        CVEC_SET_SUB(a, &D_005CAFF0->target, &D_005CAFF0->eye);
        a.w = 1.0f;
        /* vecA is float[4] (cIDBase.h:171). */
        CVEC_SUB((cVec *)self->vecA, &D_005CAFF0->eye);
        /* Copied without operator='s self-check (0x2AB4A4..0x2AB4C4). */
        b.x = ret_.x;
        b.y = ret_.y;
        b.z = ret_.z;
        b.w = 1.0f;
    }
    len = __builtin_sqrtf(capVu0LengthSq(&a));
    d = sceVu0InnerProduct(&a, &b) / len;
    if (d < len) {
        unsigned int c;

        if (d < 0.0f)
            ent->color.word &= 0xFFFFFF;
        d = d / len * 0.5f;
        c = ent->color.word;
        ent->color.word = (c & 0xFFFFFF)
            | (func_0031ED08((float)((c & 0xFF000000) >> 24) * d) << 24);
    }
    {
        cVec p0;
        cVec p1;
        cVec quad[4];
        IdPanelCfg cfg;
        float mtx[4][4];
        float inv[4][4];
        cVec sz;
        float x0, y0, x1, y1;
        unsigned short i;
        void *pkt;

        {
            int k;
            cVec *z = quad;

            for (k = 3; k != -1; k--) {
                CVEC_ZERO(*z);
                z++;
            }
        }
        cfg.n = 1;
        x0 = -0.5f;
        y0 = -0.5f;
        x1 = 0.5f;
        y1 = 0.5f;
        switch (ent->b89) {
        case 1:
            x0 = -1.0f;
            y0 = -1.0f;
            x1 = 0.0f;
            y1 = 0.0f;
            break;
        case 2:
            x0 = 1.0f;
            y0 = -1.0f;
            x1 = 0.0f;
            y1 = 0.0f;
            break;
        case 3:
            x0 = -1.0f;
            y0 = 0.0f;
            x1 = 0.0f;
            y1 = 1.0f;
            break;
        case 4:
            x0 = 0.0f;
            y0 = 0.0f;
            x1 = 1.0f;
            y1 = 1.0f;
            break;
        }
        {
            float cx, cy;
            int k;
            float *s;
            float *dp;

            CVEC_ZERO(p0);
            CVEC_ZERO(p1);
            dp = &p0.x;
            s = &D_003BD880.x;
            for (k = 3; k != -1; k--)
                *dp++ = *s++;
            dp = &p1.x;
            s = &D_003BD880.x;
            for (k = 3; k != -1; k--)
                *dp++ = *s++;
            cx = -(ent->drawX - 256.0f);
            cy = -(ent->drawY - 224.0f);
            /* The size vector is built again for each use (0x2AB754, 0x2AB788, 0x2AB7C0,
             * 0x2AB7E8). */
            VEC_SET3(sz, ent->f68 * ent->drawSclX, ent->f6C * ent->drawSclY, 0.0f);
            p0.x = (cx + sz.x * x0) * self->f40 + self->vecB[0];
            VEC_SET3(sz, ent->f68 * ent->drawSclX, ent->f6C * ent->drawSclY, 0.0f);
            p0.y = (cy + sz.y * y0) * self->f40 + self->vecB[1];
            VEC_SET3(sz, ent->f68 * ent->drawSclX, ent->f6C * ent->drawSclY, 0.0f);
            p1.x = (cx + sz.x * x1) * self->f40 + self->vecB[0];
            VEC_SET3(sz, ent->f68 * ent->drawSclX, ent->f6C * ent->drawSclY, 0.0f);
            p1.y = (cy + sz.y * y1) * self->f40 + self->vecB[1];
            VEC_SET3(quad[0], p0.x, p0.y, p0.z);
            VEC_SET3(quad[1], p1.x, p0.y, p0.z);
            VEC_SET3(quad[2], p0.x, p1.y, p0.z);
            VEC_SET3(quad[3], p1.x, p1.y, p0.z);
        }
        func_0030A548(mtx, D_005CAFF0->mtx[5]);
        mtx[3][0] = 0.0f;
        mtx[3][1] = 0.0f;
        mtx[3][2] = 0.0f;
        MtxInverse(inv[0], mtx[0]);
        for (i = 0; i < 4; i++) {
            sceVu0ApplyMatrix(&quad[i], inv, &quad[i]);
            sceVu0AddVector(&quad[i], &quad[i], self->vecA);
            quad[i].w = 1.0f;
        }
        cfg.uv[0] = ent->f70[2];
        cfg.uv[1] = ent->f70[3];
        cfg.uv[2] = ent->f70[0];
        cfg.uv[3] = ent->f70[1];
        pkt = Gp_draw_polyFT4(quad, ent->color.word, 0, tex, D_003C11B0, 0x1CF0, &cfg, 6,
                              self->h44);
        /* The packet's 64-bit word at 0x1A0, as 0012e990.c:109 writes it. */
        if (pkt != 0)
            *(long *)((char *)pkt + 0x1A0) = 0x5000D;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", cIDBase_transPanel);
#endif

}
