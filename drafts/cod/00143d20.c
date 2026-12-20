/* NON_MATCHING func_00143D20 (sn-2.95.3-136, fp_hazard_rules fdiv): 382 for 401 instructions.
 * Still differs: retail hoists -1.0, 38.0, 6.0, 1.0, the mask 0xF7FFFFFF and &ret out of the
 * loop (0x143DB8..0x143DF4) and spills the count, &ret and the mask to 0xA0..0xA8; this build
 * keeps them in the loop, so the registers differ throughout. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cIDScreen3.h"
#include "godhand/cIDBase.h"
#include "godhand/cGameObj.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

extern void *Getplayer(void);
extern void func_003A52F0(void *dst, int val, int n);
extern float capVu0Length(void *a0);
extern float sceVu0InnerProduct(void *a0, void *a1);
extern void sceVu0RotMatrix(void *dst, void *src, float *ang);

#define RADAR_MARK_NUM 64

/* 64 markers of 0x10 from 0x9C; the count follows them at 0x49C (0x1442F4). */
typedef struct RadarMark {
    float x;
    float y;
    unsigned int color;
    unsigned char kind;
    char unkD[3];
} RadarMark;

/* cIDScreen3.h:32 leaves 0x9C..0x49F as unk9C, and types player (0x98) as void *. */
#define RADAR_MARKS(s) ((RadarMark *)(s)->unk9C)
#define RADAR_COUNT(s) (*(int *)&(s)->unk9C[RADAR_MARK_NUM * sizeof(RadarMark)])
#define RADAR_PLAYER(s) ((cGameObj *)(s)->player)

/* The stack frame in retail's order. ret (0x143E80) and fwd (0x1440BC) share 0x70; tmp
 * (0x143E74) and ofs (0x143FD4) share 0x80. */
typedef struct RadarFrame {
    cVec d;
    cVec e;
    cVec rot;
    float m[4][4];
    union {
        cVec ret;
        cVec fwd;
    } r;
    union {
        cVec tmp;
        cVec ofs;
    } t;
    cVec tmp2;
} RadarFrame;

/* lo <= id < hi. The unsigned char result builds the 0/1 with a branch (0x143E08..0x143E1C),
 * as cMovie.h:68 says. */
static __inline__ unsigned char actorIdIn(int id, int lo, int hi)
{
    if (id < lo)
        return 0;
    return id < hi;
}

/* The kinds shown even out of range, compared in retail's order (0x143EE4..0x143F00). */
static __inline__ int radarAlways(int k)
{
    if (k == 5)
        return 1;
    if (k == 6)
        return 1;
    if (k == 1)
        return 1;
    if (k != 4)
        return 0;
    return 1;
}

/* One marker per object in D_00754C58 whose id is in 0x200..0x4FF and whose unk531 isn't -1
 * (0x143E50). Objects outside the range (0x143EC0, 0x143F1C) or past its edge (0x14403C)
 * count only for the always-shown kinds. Past the edge: an arrow on partB for kinds 4 and 1,
 * else on partA (0x144078), turned by the angle of the offset. Inside: a dot at the scaled
 * offset, coloured by the height difference (0x1441F8, 0x144208, 0x144270), grey for emNo
 * 0x26A (0x144294). */
__attribute__((section(".text.func_00143D20")))
void func_00143D20(cIDScreen3 *self)
{
    RadarFrame f;
    void **it;
    cGameObj *obj;
    cIDBaseEnt *ent;
    int n;
    int kind;
    float len;
    float r3;
    float ang;
    float dy;
    unsigned int color;

    n = 0;
    cVec_zero(&f.d);
    cVec_zero(&f.e);
    cVec_zero(&f.rot);
    self->player = Getplayer();
    self->entA->flags |= IDENT_FLAG_NO_DRAW;
    self->entB->flags |= IDENT_FLAG_NO_DRAW;
    for (it = D_00754C58.v->begin; it != D_00754C58.v->end && n < RADAR_MARK_NUM; it++) {
        obj = *it;
        if (!actorIdIn(obj->actorId, 0x200, 0x300) && !actorIdIn(obj->actorId, 0x300, 0x500))
            continue;
        if (obj->unk531 == -1)
            continue;
        {
            cVec *a_ = obj->pos;
            cVec *b_ = RADAR_PLAYER(self)->pos;
            cVec *r_ = &f.r.ret;

            VU0_ZERO_VSUB_XYZ_MEM(&f.t.tmp, 0, a_, b_);
            VU0_LQC2(4, &f.t.tmp, 0);
            VU0_SQC2_MEM(4, &f.r.ret, 0);
            if (&f.d != r_) {
                f.d.x = f.r.ret.x;
                f.d.y = f.r.ret.y;
                f.d.z = f.r.ret.z;
            }
        }
        f.d.y = 0.0f;
        if ((__builtin_fabsf(f.d.x) > self->pulse || __builtin_fabsf(f.d.z) > self->pulse) &&
            !radarAlways(obj->unk531))
            continue;
        if (capVu0Length(&f.d) > self->pulse && !radarAlways(obj->unk531))
            continue;
        VU0_LQC2(4, &RADAR_PLAYER(self)->rot, 0);
        VU0_SQC2_MEM(4, &f.t.tmp, 0);
        VU0_VSCALE_XYZ_MEM(&f.t.tmp, 0, -1.0f);
        VU0_LQC2(4, &f.t.tmp, 0);
        VU0_SQC2_MEM(4, &f.r.ret, 0);
        f.rot.x = f.r.ret.x;
        f.rot.y = f.r.ret.y;
        f.rot.z = f.r.ret.z;
        func_003A52F0(f.m, 0, sizeof(f.m));
        f.m[0][0] = 1.0f;
        f.m[1][1] = 1.0f;
        f.m[2][2] = 1.0f;
        f.m[3][3] = 1.0f;
        sceVu0RotMatrix(f.m, f.m, &f.rot.x);
        sceVu0ApplyMatrix(&f.d, f.m, &f.d);
        CVEC_INIT_XYZ(f.t.ofs, 0.0f, 0.0f, 6.0f);
        VU0_ZERO_VSUB_XYZ_MEM(&f.tmp2, 0, &f.d, &f.t.ofs);
        VU0_LQC2(4, &f.tmp2, 0);
        VU0_SQC2_MEM(4, &f.r.ret, 0);
        f.e.x = f.r.ret.x;
        f.e.y = f.r.ret.y;
        f.e.z = f.r.ret.z;
        len = capVu0Length(&f.e);
        r3 = self->pulse - 3.0f;
        if (len > r3) {
            if (!radarAlways(obj->unk531))
                continue;
            kind = obj->unk531;
            if (kind == 4 || kind == 1) {
                ent = self->entB;
                kind = 9;
            } else {
                ent = self->entA;
                kind = 8;
            }
            ent->flags &= ~IDENT_FLAG_NO_DRAW;
            RADAR_MARKS(self)[n].kind = kind;
            sceVu0Normalize(&f.d, &f.d);
            CVEC_INIT_XYZ(f.r.fwd, 0.0f, 0.0f, 1.0f);
            ang = capVu0Acos(sceVu0InnerProduct(&f.d, &f.r.fwd));
            if (f.d.x > 0.0f)
                ang = -ang;
            RADAR_MARKS(self)[n].x = ang;
        } else {
            VU0_LQC2(4, &f.d, 0);
            VU0_SQC2_MEM(4, &f.tmp2, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp2, 0, 1.0f / r3);
            VU0_LQC2(4, &f.tmp2, 0);
            VU0_SQC2_MEM(4, &f.t.tmp, 0);
            VU0_LQC2(4, &f.t.tmp, 0);
            VU0_SQC2_MEM(4, &f.tmp2, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp2, 0, 38.0f);
            VU0_LQC2(4, &f.tmp2, 0);
            VU0_SQC2_MEM(4, &f.r.ret, 0);
            {
                cVec *r_ = &f.r.ret;

                if (&f.d != r_) {
                    f.d.x = f.r.ret.x;
                    f.d.y = f.r.ret.y;
                    f.d.z = f.r.ret.z;
                }
            }
            RADAR_MARKS(self)[n].x = -f.d.x + 455.0f;
            RADAR_MARKS(self)[n].y = -f.d.z + 65.0f;
            dy = __builtin_fabsf(obj->pos->y - RADAR_PLAYER(self)->pos->y);
            if (dy > 0.5f && dy < 3.0f)
                color = (((unsigned char)(int)((1.0f - (dy - 0.5f) / 2.5f) * 122.0f) + 5) << 24) |
                        0x808080;
            else if (dy >= 3.0f)
                color = 0x05808080;
            else
                color = 0x80808080;
            RADAR_MARKS(self)[n].color = color;
            RADAR_MARKS(self)[n].kind = obj->unk531;
            if (obj->emNo == 0x26A)
                RADAR_MARKS(self)[n].color = IDSCREEN3_COLOR_GREY;
        }
        n++;
    }
    RADAR_COUNT(self) = n;
    self->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
    cIDBase_move(&self->base);
    cIDBase_move(&self->partC.base);
    cIDBase_stepJitter((char *)&self->partA);
    cIDBase_stepJitter((char *)&self->partB);
}
#else
INCLUDE_ASM("asm/nonmatching", func_00143D20);
#endif
