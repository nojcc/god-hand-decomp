/* sn-2.95.3-136 (C++ unit, -f=-fno-exceptions, as: "sn"). Matches retail byte for byte (432/432
 * insns, 24 relocs, frame 0xE0) under SN C++ + ps2eeas; held as a draft because
 * scripts/checks/c_flags_necessary.py exits VOID (rc=2) on a .cc unit carrying both c_flags_add
 * -f=-fno-exceptions and as: "sn" (dropping -fno-exceptions makes cc1plus emit .eh_frame, which
 * ps2eeas rejects with ".symtab is not sorted locals-first"). Plain C (--as sn) is 430/432 words in
 * frame 0x100 vs retail 0xE0; C++ with ee-as differs by 6 insns (dli 0x0000FF0000FF0000 expansion).
 * See progress/decisions_needed.md. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/vu0.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmBase.h"
#include "godhand/cWorldLight.h"
#include "godhand/espSys.h"

typedef struct EspLightData {
    char unk00[0x7C];
    float color[3];                     /* 0x7C */
    char unk88[0x13C - 0x88];
    float f40;                          /* 0x13C */
    float rate;                         /* 0x140 */
    float f144;                         /* 0x144 */
    float v20[3];                       /* 0x148 */
    float f154;                         /* 0x154 */
    float f158;                         /* 0x158 */
    char unk15C[0x16C - 0x15C];
    unsigned short state;               /* 0x16C */
    char unk16E[2];
    unsigned short id;                  /* 0x170 */
    char unk172[2];
    int owner[2];                       /* 0x174 */
    char unk17C[0x18C - 0x17C];
    unsigned char bit31;                /* 0x18C */
    unsigned char bit30;                /* 0x18D */
    unsigned char bit29;                /* 0x18E */
    unsigned char bit28;                /* 0x18F */
    unsigned char bit27;                /* 0x190 */
    unsigned char bit26;                /* 0x191 */
    unsigned char onPart;               /* 0x192 */
    unsigned char keep;                 /* 0x193 */
    unsigned char level;                /* 0x194 */
    signed char newId;                  /* 0x195 */
    unsigned char turn;                 /* 0x196 */
    unsigned char unk197;               /* 0x197 */
} EspLightData;

typedef struct EspLight {
    char unk000[0x110];
    EspLightData *data;                 /* 0x110 */
    cObjBase *owner;                    /* 0x114 */
    char unk118[0x188 - 0x118];
    float pos[3];                       /* 0x188 */
    char unk194[0x2B0 - 0x194];
    unsigned short state;               /* 0x2B0 */
    unsigned short id;                  /* 0x2B2 */
    int key;                            /* 0x2B4 */
    float f40;                          /* 0x2B8 */
    char unk2BC[0x2C4 - 0x2BC];
    unsigned char bit31;                /* 0x2C4 */
    unsigned char bit30;                /* 0x2C5 */
    unsigned char bit29;                /* 0x2C6 */
    unsigned char bit28;                /* 0x2C7 */
    unsigned char bit27;                /* 0x2C8 */
    unsigned char bit26;                /* 0x2C9 */
    unsigned char onPart;               /* 0x2CA */
    unsigned char unk2CB;               /* 0x2CB */
    unsigned char turn;                 /* 0x2CC */
    unsigned char keep;                 /* 0x2CD */
    unsigned char lit;                  /* 0x2CE */
    signed char level;                  /* 0x2CF */
    float rate;                         /* 0x2D0 */
    float f2D4;                         /* 0x2D4 */
    float f2D8;                         /* 0x2D8 */
    float f2DC;                         /* 0x2DC */
    int owner2[2];                      /* 0x2E0 */
    char unk2E8[8];
    cVec ofs;                           /* 0x2F0 */
    cVec rot;                           /* 0x300 */
    char unk310[0x350 - 0x310];
    struct cOmBase *part;               /* 0x350 */
    char unk354[0x360 - 0x354];
    cWorldLightRec rec;                 /* 0x360 */
} EspLight;

extern cWorldLight D_00604700;
extern cVec D_00747B00;
extern char D_0044E5D0[];
extern char D_0044E5E8[];
extern char D_0044E608[];
extern char D_0044E620[];
unsigned int func_002D93E8(cWorldLight *self);
/* Returns cVec via sret ($a0 out-slot, $a1 self; matches src/cod/002b6310.c). */
cVec func_002B6310(EspLight *self);
unsigned short F32toF16(float f);
void cWorldLight_Del_LightData(cWorldLight *self, unsigned short id, int key);
int cWorldLight_Set_LightData(cWorldLight *self, cWorldLightRec *src);

static __inline__ void vec_init(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void vec_assign(cVec *d, const cVec *s)
{
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static __inline__ void vecf_assign(float *d, const float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

static __inline__ void light_rec_copy(cWorldLightRec *d, const cWorldLightRec *s)
{
    int *dw;
    const int *sw;
    int n;

    d->state = s->state;
    d->id = s->id;
    d->unk04 = s->unk04;
    vecf_assign(d->v10, s->v10);
    vecf_assign(d->v20, s->v20);
    vecf_assign(d->v30, s->v30);
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    dw = d->owner;
    n = 1;
    sw = s->owner;
    while (n != -1) {
        *dw++ = *sw++;
        n--;
    }
    d->key = s->key;
    d->flags = s->flags;
    d->f5C = s->f5C;
    d->f5E = s->f5E;
    d->f60 = s->f60;
    d->f61 = s->f61;
    d->f62 = s->f62;
}

/* Initialise an effect-driven world light from its EspLightData template,
 * validate flags/id/owner, build its cWorldLightRec and register it in
 * D_00604700. Returns 0 if validation or part lookup fails, 1 on success. */
__attribute__((section(".text.func_002E7750")))
int func_002E7750(EspLight *self)
{
    cWorldLightRec rec;
    EspLightData *d;
    cObjBase *owner;

    VU0_SQC2_VF0_MEM(rec.v10, 0);
    VU0_SQC2_VF0_MEM(rec.v20, 0);
    VU0_SQC2_VF0_MEM(rec.v30, 0);
    d = self->data;
    self->state = d->state;
    self->id = d->id;
    self->owner2[0] = d->owner[0];
    self->owner2[1] = d->owner[1];
    self->f40 = d->f40;
    self->rate = d->rate;
    self->f2D4 = d->f144;
    self->f2D8 = d->f154;
    self->f2DC = d->f158;
    self->bit31 = d->bit31;
    self->bit30 = d->bit30;
    self->bit29 = d->bit29;
    self->bit28 = d->bit28;
    self->bit27 = d->bit27;
    self->bit26 = d->bit26;
    self->onPart = d->onPart;
    self->keep = d->keep;
    self->level = d->level - 1;
    self->turn = d->turn;
    self->unk2CB = d->unk197;
    if (!self->bit31 && !self->bit30 && !self->bit29 && !self->bit28
        && !self->onPart && !self->keep) {
        func_002D9F68(self, (int)D_0044E5D0);
        return 0;
    }
    if (self->data->newId != 0)
        self->id = func_002D93E8(&D_00604700);
    if (self->level >= 0)
        self->lit = 1;
    else
        self->lit = 0;
    if (self->id == 0) {
        func_002D9F68(self, (int)D_0044E5E8);
        return 0;
    }
    owner = self->owner;
    if ((self->onPart || self->keep) && owner == 0) {
        func_002D9F68(self, (int)D_0044E608);
        return 0;
    }
    rec.state = self->state;
    rec.id = self->id;
    self->key = (int)owner;
    rec.f40 = self->f40;
    rec.v30[0] = self->pos[0];
    rec.v30[1] = self->pos[1];
    rec.v30[2] = self->pos[2];
    rec.unk04 = 0;
    rec.key = (int)owner;
    rec.f44 = 0.0f;
    rec.f48 = 0.0f;
    {
        cVec v = func_002B6310(self);
        vecf_assign(rec.v10, &v.x);
    }
    rec.v20[0] = self->data->v20[0];
    rec.v20[1] = self->data->v20[1];
    rec.v20[2] = self->data->v20[2];
    vec_assign(&self->ofs, &D_00747B00);
    if (self->onPart) {
        rec.state = 1;
        rec.key = self->key;
        self->bit26 = 0;
        {
            cVec c;
            vec_init(&c, self->data->color[0], self->data->color[1], self->data->color[2]);
            vec_assign(&self->ofs, &c);
        }
        {
            int frame[3];
            self->part = cOmBase_childAt((cOmBase *)owner, frame, 0);
        }
        if (self->part == 0) {
            func_002D9F68(self, (int)D_0044E620);
            return 0;
        }
        if (self->turn == 0)
            self->turn = 1;
    } else if (self->keep == 0) {
        self->key = 0;
        rec.key = 0;
    }
    if (self->bit26) {
        cVec c;
        vec_init(&c, self->data->color[0], self->data->color[1], self->data->color[2]);
        vecf_assign(rec.v10, &c.x);
    }
    rec.f5E = (int)(self->rate * 100.0f);
    rec.owner[WORLDLIGHT_OWNER_IDX] = self->owner2[0];
    rec.owner[WORLDLIGHT_OWNER_USE] = self->owner2[1];
    rec.f5C = F32toF16(self->f2D4);
    rec.f61 = (int)(self->f2D8 * 100.0f);
    rec.f62 = F32toF16(self->f2DC);
    rec.flags = 0;
    if (self->bit31)
        rec.flags |= 0x80000000;
    if (self->bit30)
        rec.flags |= 0x40000000;
    else
        rec.flags &= ~0x40000000;
    if (self->bit29)
        rec.flags |= 0x20000000;
    else
        rec.flags &= ~0x20000000;
    if (self->bit28)
        rec.flags |= 0x10000000;
    else
        rec.flags &= ~0x10000000;
    if (self->bit27)
        rec.flags |= 0x08000000;
    else
        rec.flags &= ~0x08000000;
    if (self->onPart)
        rec.flags |= 0x00040000;
    else
        rec.flags &= ~0x00040000;
    if (self->bit26)
        rec.flags |= 0x04000000;
    else
        rec.flags &= ~0x04000000;
    if (self->bit26)
        rec.flags |= 0x01000000;
    else
        rec.flags &= ~0x01000000;
    if (self->lit)
        rec.flags |= 0x00100000;
    else
        rec.flags &= ~0x00100000;
    vec_assign(&self->rot, &D_00747B00);
    light_rec_copy(&self->rec, &rec);
    cWorldLight_Del_LightData(&D_00604700, self->id, self->key);
    cWorldLight_Set_LightData(&D_00604700, &rec);
    return 1;
}

#else
INCLUDE_ASM("nonmatching", func_002E7750);
#endif

}
