/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * C++ for the slot order, as drafts/cod/0028f108.cc: d (0x10), v (0x20) and p (0x30), with
 * the subtractions' temporaries (0x20, 0x40) as block locals (sqc2 at 0x28F608, 0x28F660).
 * func_0028F5B0: 338 for 341 instructions. Retail computes &d and the second temporary's
 * address before the subtractions (0x28F5EC, 0x28F62C) and loads the player's z, x and y
 * before storing them (0x28F620..0x28F648); this build interleaves them. Case 0x209 keeps
 * its own self-check and z store (0x28FA2C..0x28FA38), which this build shares with the
 * other cases. */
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

/* The enemy fields 0028ebf0.c:8-28 names, the same view, with the three floats this
 * function keeps at 0x634..0x63C (0x28F8BC, 0x28F8F4, 0x28F8F0). */
typedef struct EmInitView {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x62C - 0x5AC];
    unsigned short unk62C;              /* 0x62C */
    char pad62E[2];
    float unk630;                       /* 0x630 */
    float unk634;                       /* 0x634 */
    float unk638;                       /* 0x638 */
    float unk63C;                       /* 0x63C */
    char unk640[0x644 - 0x640];
    float unk644;                       /* 0x644 */
    char unk648[0x660 - 0x648];
    cIDBaseObj *anim;                   /* 0x660 */
} EmInitView;

/* Updates the enemy's bar display (anim, 0x660; set in 0028ebf0.c:56-59). d is the
 * camera's view direction (target - eye, 0x28F5F8..0x28F61C) and v the direction from the
 * player to the enemy (0x28F620..0x28F680); dot is their cosine and len the distance
 * (capVu0Length, 0x28F670). With bit 4 of unk62C (0x28F6B4) unk644 is multiplied by 0.8,
 * or set to 0 below 0.0001 (0x28F6D4..0x28F6F8). Otherwise nothing more unless len is
 * below 10 and dot above -0.7 (0x28F708, 0x28F728). Then: entry 0's scale is 1
 * (0x28F790, 0x28F7AC); for dot between -0.7 and 0 (0x28F7A8, 0x28F7B8) its width and
 * alpha are (dot + 0.7) / 0.7, else for len above 4 (0x28F81C) the alpha is
 * (10 - len) / 6, else full, each times unk644 (0x28F7C0..0x28F89C). Entries 1 and 2 get
 * width hp / hpMax (0x28F93C, 0x28F958). unk63C decays by 0.7 each call (0x28F8B8); when
 * hp has changed since unk634 (0x28F8CC) it is set to 1 with unk638 = unk630 and unk634 =
 * hp (0x28F8E4..0x28F8FC), and once below 0.001 it is cleared (0x28F910..0x28F924).
 * Entry 3's width is unk638, and entries 2 and 3 take alpha unk63C (0x28F960..0x28F98C).
 * unk630 eases 7% toward hp / hpMax (0x28F990..0x28F9A8); h44 = id (0x28F9AC). By emNo
 * (0x28F9B0..0x28F9BC): 0x223 sets f40 and vecB (0.6, 0.55, 0) (0x28F9C4), 0x209 f40 and
 * (-0.3, -0.3, 0) (0x28F9F0), others f40 and (-0.3, 0.2, 0) (0x28FA3C). vecA = pos
 * (0x28FAA0..0x28FAC8), then the bar is moved and drawn (0x28FACC, 0x28FAD4). */
__attribute__((section(".text.func_0028F5B0")))
void func_0028F5B0(EmInitView *self, cVec *pos)
{
    cIDBaseEnt *w[4];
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
    CVEC_INIT_XYZ(p, pl->mtx[12], pl->mtx[13], pl->mtx[14]);
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, self->pos, &p);
        CVEC_COPY(v, &o);
    }
    float len = capVu0Length(&v);
    sceVu0Normalize(&v, &v);
    float dot = d.x * v.x + d.y * v.y + d.z * v.z;
    if (self->unk62C & 4) {
        if (self->unk644 >= 0.0001f)
            self->unk644 *= 0.8f;
        else
            self->unk644 = 0.0f;
    }
    if (len < 10.0f && dot > -0.7f) {
        unsigned int col;
        unsigned int col2;

        w[0] = cIDBase_getIDWork(self->anim, 0);
        w[1] = cIDBase_getIDWork(self->anim, 1);
        w[2] = cIDBase_getIDWork(self->anim, 2);
        w[3] = cIDBase_getIDWork(self->anim, 3);
        /* col2 is kept: retail holds 0x808080 in a2 for the first branch and for entries 2
         * and 3 (0x28F794, 0x28F940); "335 for 341 instructions" with the constant at
         * each use. */
        col = 0x80808080;
        col2 = 0x808080;
        w[0]->sclX = 1.0f;
        w[0]->sclY = 1.0f;
        if (dot < 0.0f && dot > -0.7f) {
            float f = (dot + 0.7f) / 0.7f;

            /* The width after the alpha: retail stores it between the two multiplies
             * (0x28F7EC); "339 for 341 instructions" with it first. */
            col = col2 | ((int)(f * 128.0f * self->unk644) << 24);
            w[0]->sclX = f;
        } else if (len > 4.0f) {
            col = (col & 0xFFFFFF) | ((int)((10.0f - len) / 6.0f * 128.0f * self->unk644) << 24);
        } else {
            col = (col & 0xFFFFFF) | ((int)(self->unk644 * 128.0f) << 24);
        }
        w[0]->colorBase.word = col;
        float hpNow = (float)self->hp;
        float hp = hpNow / self->hpMax;

        self->unk63C *= 0.7f;
        if (self->unk634 != hpNow) {
            self->unk63C = 1.0f;
            self->unk638 = self->unk630;
            self->unk634 = hpNow;
        } else if (self->unk63C < 0.001f) {
            self->unk634 = hpNow;
            self->unk63C = 0.0f;
        }
        w[2]->sclX = hp;
        w[1]->sclX = hp;
        w[3]->sclX = self->unk638;
        col2 = (col2 & 0xFFFFFF) | ((int)(self->unk63C * 128.0f) << 24);
        w[2]->colorBase.word = col2;
        w[3]->colorBase.word = col2;
        self->unk630 -= (self->unk630 - hp) * 0.07f;
        /* id is kept in an int: retail reads it with lh (0x28F994); stored directly
         * this build has lhu (90 words differ instead of 87, match_check). */
        int id = self->id;

        self->anim->h44 = id;
        /* Case 0x223 first and vecB set in each case: retail falls through to 0x223's
         * block (0x28F9BC) and 0x209 keeps its own copy (0x28FA18..0x28FA38);
         * "340 for 341 instructions" with 0x209 first (112 words differ, match_check)
         * and "336 for 341 instructions" with one vecB copy after the switch. */
        switch (self->emNo) {
        case 0x223:
            self->anim->f40 = 0.0096956f;
            CVEC_INIT_XYZ(p, 0.6f, 0.55f, 0.0f);
            CVEC_PUT((cVec *)self->anim->vecB, p);
            break;
        case 0x209:
            self->anim->f40 = 0.0144927f;
            CVEC_INIT_XYZ(p, -0.3f, -0.3f, 0.0f);
            CVEC_PUT((cVec *)self->anim->vecB, p);
            break;
        default:
            self->anim->f40 = 0.0144927f;
            CVEC_INIT_XYZ(p, -0.3f, 0.2f, 0.0f);
            CVEC_PUT((cVec *)self->anim->vecB, p);
            break;
        }
        CVEC_COPY(p, pos);
        CVEC_PUT((cVec *)self->anim->vecA, p);
        cIDBase_move(self->anim);
        cIDBase_trans(self->anim);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0028F5B0);
#endif

}
