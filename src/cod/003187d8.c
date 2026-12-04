/* sn-2.95.3-136 matched TU. */
#include "godhand/cObj.h"
#include "godhand/cModel.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

/* The scroll object's setup record. */
typedef struct ScrollSet {
    char unk00[0x34];
    union {
        int flags;                      /* 0x34 */
        unsigned char flagByte[4];
    } u;
    char unk38[6];
    unsigned short uvSpeedU;            /* 0x3E F16 */
    unsigned short uvSpeedV;            /* 0x40 F16 */
    char unk42[2];
    float life;                         /* 0x44 seconds */
    unsigned short fadeIn;              /* 0x48 F16 */
    char unk4A[2];
    float rot[3];                       /* 0x4C degrees */
} ScrollSet;

typedef struct objScroll {
    COBJ_FIELDS
    cVec unk310;                        /* 0x310 */
    ScrollSet *set;                     /* 0x320 */
    float uvSpeed[2];                   /* 0x324 */
    unsigned char unk32C;
    unsigned char unk32D;
    unsigned char unk32E;
    char unk32F;
    unsigned short unk330;
    char unk332[0xE];
    cVec startRot;                      /* 0x340 radians */
    unsigned int bits[1];               /* 0x350 */
} objScroll;

extern void func_00319CC0(void *self, int value);
extern void func_00319E00(void *a0);
extern void func_0031D2F8(char *model, int idx);
extern void func_0031A0B8(void *a0, unsigned int a1);
extern void func_0031A088(char *a0, unsigned int a1);
extern float F16toF32(unsigned short half);
extern cModelNode *cModel_getMeshPtr(cModel *self, int n);

static __inline__ void objScroll_copyVec3(cVec *dst, const cVec *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ unsigned long ScrollSet_hasDrawMode3(const ScrollSet *set)
{
    unsigned long b = set->u.flagByte[1];

    return b >> 7;
}

static __inline__ int ScrollSet_hasBit26(int flags)
{
    return flags & 0x4000000;
}

static __inline__ int ScrollSet_hasBit25(int flags)
{
    return flags & 0x2000000;
}

static __inline__ unsigned long ScrollSet_hasBit4(unsigned long flags)
{
    return (flags >> 4) & 1;
}

static __inline__ unsigned long ScrollSet_hasBit5(unsigned long flags)
{
    return (flags >> 5) & 1;
}

/* objScroll's init: resets the state bytes, sets up both packet buffers, applies the
 * setup record's display flags, scroll speeds, life and fade, and its start rotation. */
__attribute__((section(".text.func_003187D8")))
int func_003187D8(objScroll *self)
{
    cVec rot;

    self->unk32D = 0;
    self->mode = 0;
    self->phase = 0;
    self->step = 0;
    self->stepArg = 0;
    self->unk32C = 1;
    self->unk2F0 |= 0x800;
    self->unk32E = 0xFF;
    self->unk330 = 0xFFFF;
    func_00319CC0(self, 10);
    D_007474A0.frame++;
    func_00319CC0(self, 10);
    D_007474A0.frame--;
    func_00319E00(self);
    if (self->set->u.flags & CMODEL_MESH_FAR)
        func_0031D2F8((char *)self, 0);
    if (self->set->u.flags & 0x40000) {
        self->objFlags |= CMODEL_F_HIDDEN;
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x2000;
    }
    if (self->set->u.flags & 0x80000000) {
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x4000;
        self->drawPrio = 1;
    }
    if (self->set->u.flags & CMODEL_MESH_SPECIAL) {
        self->drawKind = 3;
        self->id = 4;
        self->drawPrio = 1;
    }
    if (ScrollSet_hasDrawMode3(self->set)) {
        self->drawKind = 3;
        self->id = 3;
        self->drawPrio = 1;
    }
    if (self->set->u.flags & CMODEL_MESH_TO_BIT23)
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x800000;
    self->uvSpeed[0] = F16toF32(self->set->uvSpeedU);
    self->uvSpeed[1] = F16toF32(self->set->uvSpeedV);
    self->texFlags |= 0x80000000;
    self->life = (int)(self->set->life * 10.0f);
    self->fadeLen = self->life * 15 / 100;
    self->texFlags |= 0x40000000;
    self->fadeIn = F16toF32(self->set->fadeIn);
    cVec_set4(&rot, self->set->rot[0] * 0.017453292f, self->set->rot[1] * 0.017453292f,
              self->set->rot[2] * 0.017453292f, 1.0f);
    cVec_copy3(&self->startRot, &rot);
    func_0031A0B8(self, 3);
    if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f)
        func_0031A088((char *)self, 3);
    objScroll_copyVec3(&self->unk310, (const cVec *)D_003BD890);
    if (ScrollSet_hasBit4(self->set->u.flags))
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= CMODEL_NODE_HIDE;
    {
        int fl = self->set->u.flags;

        if (ScrollSet_hasBit26(fl) || ScrollSet_hasBit25(fl) || ScrollSet_hasBit5(fl))
            self->bits[0] |= 0x20000000;
    }
    return 1;
}
