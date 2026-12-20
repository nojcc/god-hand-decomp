/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * C++ for the slot order: d (0x10), v (0x20) and p (0x30) each take their slot where they
 * are declared, and the two subtractions' temporaries (0x20, 0x40) are block locals (sqc2
 * at 0x28F154, 0x28F1AC).
 * func_0028F108: 71 words differ (of 297). Retail keeps the player in s0, &v in s1 and &p
 * in s2 (0x28F13C, 0x28F168, 0x28F188); this build has s1, s2 and s0, and orders the
 * player position loads and stores, the second subtraction (0x28F184..0x28F1C4) and the
 * first vecB setup's stores (0x28F218..0x28F240) differently. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cGameObj.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDBaseFn.h"
#include "godhand/cVec.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"

extern float capVu0Length(void *a0);

/* The enemy fields 0028ebf0.c:8-28 names, the same view. */
typedef struct EmInitView {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x62C - 0x5AC];
    unsigned short unk62C;              /* 0x62C */
    char pad62E[2];
    float unk630;                       /* 0x630 */
    char unk634[0x644 - 0x634];
    float unk644;                       /* 0x644 */
    char unk648[0x660 - 0x648];
    cIDBaseObj *anim;                   /* 0x660 */
} EmInitView;

/* Places and fades the enemy's HUD bar (anim, 0x660). d is the camera's view direction
 * (target - eye, 0x28F158..0x28F17C) and v the direction from the player to the enemy
 * (0x28F184..0x28F1DC); dot is their cosine and len the player's distance. Puts the bar's
 * vecB at (-0.3, 0.2, 0) (0x28F23C). With bit 4 of unk62C (0x28F260) unk644 is multiplied
 * by 0.8, or set to 0 below 0.0001 (0x28F280). When unk630 is above 0.001, len below 10 and
 * dot above -0.7 (0x28F2BC, 0x28F2D8, 0x28F2F8), it sets the bar: entry 0's scale to 1;
 * for dot between -0.7 and 0 (0x28F358, 0x28F368) its width and alpha to
 * (dot + 0.7) / 0.7, else for len above 4 (0x28F3CC) alpha (10 - len) / 6, else full
 * alpha, each times unk644 (0x28F38C..0x28F430); entry 1's width to hp / hpMax, entry
 * 2's to unk630, which then eases 7% toward it (0x28F45C..0x28F4AC); h44 to id; f40 and
 * vecB's x (-0.35 for emNo 0x209, -0.3 else, 0x28F4B8); vecA to pos (0x28F544); then
 * moves and draws the bar (0x28F570, 0x28F578). */
__attribute__((section(".text.func_0028F108")))
void func_0028F108(EmInitView *self, cVec *pos)
{
    cIDBaseEnt *w[3];
    cGameObj *pl = Getplayer();
    struct cCamera *cam = D_005CAFF0;
    cVec d;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &cam->target, &cam->eye);
        CVEC_COPY(d, &o);
    }
    sceVu0Normalize(&d, &d);
    cVec v;
    cVec p;
    p.x = pl->mtx[12];
    p.y = pl->mtx[13];
    p.z = pl->mtx[14];
    p.w = 1.0f;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, self->pos, &p);
        CVEC_COPY(v, &o);
    }
    float len = capVu0Length(&v);
    sceVu0Normalize(&v, &v);
    float dot = d.x * v.x + d.y * v.y + d.z * v.z;
    CVEC_INIT_XYZ(p, -0.3f, 0.2f, 0.0f);
    /* vecA and vecB are float[4] in cIDBase.h:171-172. */
    CVEC_PUT((cVec *)self->anim->vecB, p);
    if (self->unk62C & 4) {
        if (self->unk644 >= 0.0001f)
            self->unk644 *= 0.8f;
        else
            self->unk644 = 0.0f;
    }
    if (self->unk630 > 0.001f && len < 10.0f && dot > -0.7f) {
        unsigned int col;

        w[0] = cIDBase_getIDWork(self->anim, 0);
        w[1] = cIDBase_getIDWork(self->anim, 1);
        w[2] = cIDBase_getIDWork(self->anim, 2);
        col = 0x80808080;
        w[0]->sclX = 1.0f;
        w[0]->sclY = 1.0f;
        if (dot < 0.0f && dot > -0.7f) {
            float f = (dot + 0.7f) / 0.7f;

            /* The width after the alpha: retail stores it between the two multiplies
             * (0x28F3A8); "294 for 297 instructions" with it first. */
            col = (col & 0xFFFFFF) | ((int)(f * 128.0f * self->unk644) << 24);
            w[0]->sclX = f;
        } else if (len > 4.0f) {
            col = (col & 0xFFFFFF) | ((int)((10.0f - len) / 6.0f * 128.0f * self->unk644) << 24);
        } else {
            col = (col & 0xFFFFFF) | ((int)(self->unk644 * 128.0f) << 24);
        }
        /* One store after the three branches: retail merges them into one tail
         * (0x28F434..0x28F458); "302 for 297 instructions" with a store in each. */
        w[0]->colorBase.word = col;
        float hp = (float)self->hp / self->hpMax;

        w[1]->sclX = hp;
        w[2]->sclX = self->unk630;
        self->unk630 -= (self->unk630 - hp) * 0.07f;
        /* id is kept in an int: retail reads it with lh (0x28F498); with
         * self->id stored directly this build has lhu, "74 words differ (of 297)". */
        int id = self->id;

        self->anim->h44 = id;
        float x;

        if (self->emNo == 0x209) {
            self->anim->f40 = 0.00724635f;
            x = -0.35f;
        } else {
            self->anim->f40 = 0.00724635f;
            x = -0.3f;
        }
        CVEC_INIT_XYZ(p, x, 0.2f, 0.0f);
        CVEC_PUT((cVec *)self->anim->vecB, p);
        CVEC_COPY(p, pos);
        CVEC_PUT((cVec *)self->anim->vecA, p);
        cIDBase_move(self->anim);
        cIDBase_trans(self->anim);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0028F108);
#endif

}
