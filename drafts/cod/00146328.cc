/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) for the block-scoped temporaries: ret_ of
 * the first spoke and the rotation vector share 0x400 (retail 0x1464FC, 0x14656C).
 * Not matching yet: 264 words where retail has 263. This build keeps &p in s5 through the
 * spoke loop and spills &t; retail forms &p and m again in each pass (0x146590, 0x146594)
 * and keeps &t in fp (0x146468, 0x146638). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cIDBaseScreen.h"
#include "godhand/cIDBaseFn.h"
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

#define SCR_FAN_VTX_NUM 0x21

extern void *func_003A52F0(void *dst, int c, int n);
extern void sceVu0RotMatrix(void *dst, void *src, void *rot);
/* Assembly, no declaration in include/; parameters as this call passes them (retail
 * 0x146604..0x14664C). s[i] and t[i] go into each vertex's ST data (0x15C6F4, 0x15C440,
 * 0x15C7E0..0x15C80C). */
extern void *func_0015C410(cScrVtx *v, float *s, float *t, int n, unsigned int color, int arg5,
                           void *tex, int drawMode, int arg8, cScrTexCfg *cfg, int colorNo,
                           int fontNo);

/* In phase 2 (retail 0x146370): draws extraA, then a fan of 33 vertices round the centre c
 * = (posX + 1.0, posY) of extraA's entry 0 (0x1463C4..0x146434): c, c + (0, -26.0), and 31
 * more, the offset turned by timer * 6.284 / D_003BD70C / 31 each time and scaled by 0.9 in
 * x and 0.99 in y (0x146590..0x146600), queued through func_0015C410 with texture 0xE; a
 * packet that comes back gets SCR_PKT_TAG (0x146664); then extraB is drawn. Then the rows:
 * in phase 2 with unk2A4 above 1.0, rows 2, 1, 0, 3, 4 (0x1466A0..0x1466C4); otherwise,
 * unless the phase is 0, rows 1, 0, 2, 3, 4 (0x1466D8..0x1466FC); in phase 0, none. */
__attribute__((section(".text.func_00146328")))
void func_00146328(cIDBaseScreen *self)
{
    if (self->phase == 2) {
        cScrTexCfg cfg;
        cVec c;
        cVec p;
        float m[4][4];
        cScrVtx vtx[SCR_FAN_VTX_NUM];
        float s[SCR_FAN_VTX_NUM];
        float t[SCR_FAN_VTX_NUM];
        void *tex;
        float angle;
        int i;
        void *pkt;

        cIDBase_trans(&self->extraA.id);
        cfg.mode = SCR_TEX_RECT;
        cfg.u0 = 0.0f;
        cfg.v0 = 0.0f;
        cfg.u1 = 1.0f;
        cfg.v1 = 1.0f;
        tex = cIDManager_getTexAddr_2ACE28(D_003C2388, 0xE);
        cVec_set4(&c, cIDBase_getIDWork(&self->extraA.id, 0)->posX + 1.0f,
                  cIDBase_getIDWork(&self->extraA.id, 0)->posY, 0.0f, 1.0f);
        /* (short): retail reads timer with lh (0x1463F0); the field is unsigned short
         * (cIDBaseScreen.h:69), which gives lhu. */
        angle = (float)(short)self->timer * 6.284f / (float)D_003BD70C / 31.0f;
        cVec_set4(&p, 0.0f, -26.0f, 0.0f, 1.0f);
        /* Counted down to -1 through a pointer, as retail does (0x146494..0x1464AC), in the
         * form of 001931a0.c:28; counted up it is 266 for 263 instructions. */
        {
            cScrVtx *v = vtx;
            int n;

            for (n = SCR_FAN_VTX_NUM - 1; n != -1; n--) {
                CVEC_ZERO(*v);
                v++;
            }
        }
        vtx[0].x = c.x;
        vtx[0].y = c.y;
        vtx[0].z = c.z;
        t[0] = 0.5f;
        s[0] = 1.0f;
        {
            CVEC_TEMPS;

            CVEC_COPY(tmp_, &c);
            CVEC_ADD_TO(tmp_, &p);
            CVEC_COPY(ret_, &tmp_);
            vtx[1].x = ret_.x;
            vtx[1].y = ret_.y;
            vtx[1].z = ret_.z;
        }
        s[1] = 0.0f;
        t[1] = 0.0f;
        func_003A52F0(m, 0, sizeof(m));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
        {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, angle, 1.0f);
            sceVu0RotMatrix(m, m, &rot);
        }
        for (i = 2; i < SCR_FAN_VTX_NUM; i++) {
            sceVu0ApplyMatrix(&p, m, &p);
            /* v: one pointer for x and y (retail 0x1465D4, 0x1465E8); with vtx[i] twice
             * this build keeps two, 269 for 263 instructions. */
            {
                cScrVtx *v = &vtx[i];

                v->x = p.x * 0.9f + c.x;
                v->y = p.y * 0.99f + c.y;
            }
            s[i] = 0.0f;
            t[i] = (float)(i - 2) / 31.0f;
        }
        pkt = func_0015C410(vtx, s, t, SCR_FAN_VTX_NUM, 0x80808080, 1, tex,
                            D_003C11B0, 0x1CF0, &cfg, 6, 5);
        if (pkt != 0) {
            *(long *)((char *)pkt + 0x1A0) = SCR_PKT_TAG;
        }
        cIDBase_trans(&self->extraB.id);
    }
    if (self->phase == 2 && self->unk2A4 > 1.0f) {
        cIDBase_trans(&self->row[2].id);
        cIDBase_trans(&self->row[1].id);
        cIDBase_trans(&self->row[0].id);
        cIDBase_trans(&self->row[3].id);
        cIDBase_trans(&self->row[4].id);
    } else if (self->phase != 0) {
        cIDBase_trans(&self->row[1].id);
        cIDBase_trans(&self->row[0].id);
        cIDBase_trans(&self->row[2].id);
        cIDBase_trans(&self->row[3].id);
        cIDBase_trans(&self->row[4].id);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00146328);
#endif

}
