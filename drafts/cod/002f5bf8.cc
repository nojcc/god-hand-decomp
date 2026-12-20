/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 *
 * func_002F5BF8: 356 for 352 instructions. The frame (0x150) and every stack slot match.
 * Retail forms &grav (sp+0x50) afresh for the scale and the apply (0x2F5D98, 0x2F5DAC) and
 * puts it in s3 only before the last loop (0x2F604C), where this build keeps it in s7 from
 * the scale on; retail hoists 0.1 and 0.0 into f22 and f20 before the second loop
 * (0x2F5E48..0x2F5E58), where this build loads 0.1 inside it. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* Takes the ScrollObj that is local to src/cod/00149378.c:86. */
extern void ScrollObj_advanceScroll(void *self);
extern float capVu0Length(void *a0);                                 /* as src/cod/001468b0.c:15 */
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);      /* as src/cod/002e6868.c:44 */
extern cVec D_0061B6E0;
extern int D_0061B6F0;

typedef struct ChainData {
    int unk00;
    unsigned int flags;                 /* 0x04 ESP_DATA_PAUSE, tested at 0x2F5C74 */
    char unk08[0x197 - 0x8];
    signed char wind;                   /* 0x197, tested at 0x2F605C */
} ChainData;

typedef struct ChainObj {
    char unk000[0x110];
    ChainData *data;                    /* 0x110, loaded at 0x2F5C6C */
    char unk114[0x11D - 0x114];
    unsigned char lockFlags;            /* 0x11D, bit 1 tested at 0x2F5C84 */
    char unk11E[0x249 - 0x11E];
    signed char count;                  /* 0x249, the loop bound at 0x2F5DBC */
    char unk24A[0x2BC - 0x24A];
    cVec *pos;                          /* 0x2BC, indexed at 0x2F5DD4 */
    char unk2C0[0x2F0 - 0x2C0];
    cVec *vel;                          /* 0x2F0, indexed at 0x2F5E14 */
    char unk2F4[0x300 - 0x2F4];
    cVec grav;                          /* 0x300, copied at 0x2F5D48 */
    float maxLen;                       /* 0x310, compared at 0x2F5E9C */
    float stiff;                        /* 0x314, the scale at 0x2F5E04 */
    float damp;                         /* 0x318, the scale at 0x2F60D4 */
    float windAmp;                      /* 0x31C, read at 0x2F5D04 */
    float windSpeed;                    /* 0x320, added at 0x2F5C3C */
    float tiltY;                        /* 0x324, read at 0x2F5C58 */
    float tiltZ;                        /* 0x328, read at 0x2F5C5C */
    unsigned char windLinks;            /* 0x32C, compared at 0x2F6068 */
    char unk32D[3];
    float windPhase;                    /* 0x330, read at 0x2F5C38 */
} ChainObj;

/* Steps a chain of count points. windPhase advances by windSpeed (0x2F5C3C). The rotation
 * (0, tiltY, tiltZ) is scaled by D_00741DC0 * D_00747A14 when the data isn't paused and
 * lockFlags bit 1 is set, or when SYSFLAG_SLOWMO is set (0x2F5C74..0x2F5CA0), and builds
 * mtx. The wind D_0061B6E0 is zeroed on the first call only (0x2F5CE4), set from windAmp
 * and windPhase and rotated; grav is scaled on the same test (0x2F5D60..0x2F5D90) and
 * rotated. The first loop (0x2F5DC4) pulls each point's velocity towards the point before
 * it. The second loop (0x2F5E40) pulls each point towards the next; when maxLen is nonzero
 * (0x2F5EA4) and the link is longer (0x2F5EC4), the next point is placed at maxLen and its
 * velocity loses a tenth of the pull. The third loop (0x2F6030) adds the wind, decaying by
 * 0.97 a link, to the first windLinks points when data->wind is set (0x2F6060, 0x2F6070),
 * then adds grav, damps and moves each point. Point 0 is set from StoreVecFromFieldB0
 * (0x2F611C). */
__attribute__((section(".text.func_002F5BF8")))
void func_002F5BF8(ChainObj *self)
{
    float mtx[16];
    cVec rot;
    cVec grav;
    float k = 1.0f;
    int i;

    ScrollObj_advanceScroll(self);
    self->windPhase += self->windSpeed;
    self->windPhase = Adjust_theta(self->windPhase);
    CVEC_ZERO(rot);
    rot.y = self->tiltY;
    rot.z = self->tiltZ;
    rot.x = 0.0f;
    if (((self->data->flags & ESP_DATA_PAUSE) == 0 && (self->lockFlags & 1)) ||
        (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
        sceVu0ScaleVector(&rot, &rot, D_00741DC0 * D_00747A14);
    MtxInitRotVec(mtx, &rot.x, 4);
    if (D_0061B6F0 == 0) {
        CVEC_ZERO(D_0061B6E0);
        D_0061B6F0 = 1;
    }
    D_0061B6E0.x = self->windAmp * capVu0Sin(self->windPhase);
    D_0061B6E0.y = 0.0f;
    D_0061B6E0.z = self->windAmp * capVu0Cos(self->windPhase * 1.3f);
    sceVu0ApplyMatrix(&D_0061B6E0, mtx, &D_0061B6E0);
    CVEC_COPY(grav, &self->grav);
    if (((self->data->flags & ESP_DATA_PAUSE) == 0 && (self->lockFlags & 1)) ||
        (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
        sceVu0ScaleVector(&grav, &grav, D_00741DC0 * D_00747A14);
    sceVu0ApplyMatrix(&grav, mtx, &grav);
    for (i = self->count - 1; i > 0; i--) {
        cVec d;

        {
            cVec o;
            cVec *p = &self->pos[i];

            VU0_ZERO_VSUB_XYZ_MEM(&o, 0, p - 1, p);
            CVEC_COPY(d, &o);
        }
        sceVu0ScaleVector(&d, &d, self->stiff);
        VU0_VADD_XYZ_IP(&self->vel[i], 0, &d);
    }
    for (i = 0; i < self->count - 1; i++) {
        cVec d;

        {
            cVec o;

            VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &self->pos[i + 1], &self->pos[i]);
            CVEC_COPY(d, &o);
        }
        cVec f;

        CVEC_ZERO(f);
        if (self->maxLen != 0.0f) {
            float len = capVu0Length(&d);

            if (self->maxLen < len) {
                cVec out;
                cVec acc;
                cVec part;

                CVEC_MUL_SCALAR(d, self->maxLen / len);
                CVEC_COPY(acc, &self->pos[i]);
                VU0_VADD_XYZ_IP(&acc, 0, &d);
                CVEC_COPY(out, &acc);
                CVEC_PUT(&self->pos[i + 1], out);
                VU0_ZERO_VSUB_XYZ_MEM(&acc, 0, &self->pos[i + 1], &self->pos[i]);
                CVEC_COPY(out, &acc);
                d.x = out.x;
                d.y = out.y;
                d.z = out.z;
                /* Retail scales in part, copies it to acc and back, then scales again
                 * (0x2F5F8C..0x2F5FBC): d * stiff * 0.1 as two by-value products. */
                CVEC_COPY(part, &d);
                CVEC_MUL_SCALAR(part, self->stiff);
                CVEC_COPY(acc, &part);
                CVEC_COPY(part, &acc);
                CVEC_MUL_SCALAR(part, 0.1f);
                CVEC_COPY(out, &part);
                VU0_VSUB_XYZ_IP(&self->vel[i + 1], 0, &out);
            }
        }
        sceVu0ScaleVector(&f, &d, self->stiff);
        VU0_VADD_XYZ_IP(&self->vel[i], 0, &f);
    }
    for (i = 1; i < self->count; i++) {
        if (self->data->wind != 0 && i < self->windLinks) {
            cVec d;

            {
                cVec o;

                CVEC_COPY(o, &D_0061B6E0);
                CVEC_MUL_SCALAR(o, k);
                CVEC_COPY(d, &o);
            }
            VU0_VADD_XYZ_IP(&self->pos[i], 0, &d);
            k *= 0.97f;
        }
        VU0_VADD_XYZ_IP(&self->vel[i], 0, &grav);
        sceVu0ScaleVector(&self->vel[i], &self->vel[i], self->damp);
        VU0_VADD_XYZ_IP(&self->pos[i], 0, &self->vel[i]);
    }
    {
        cVec d;

        StoreVecFromFieldB0_2B6160(&d, self);
        CVEC_PUT(self->pos, d);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002F5BF8);
#endif

}
