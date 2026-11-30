/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cGrid.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/espSys.h"
#include "godhand/vu0.h"

typedef struct cOm183980Faces {
    unsigned int words[6][4];
} cOm183980Faces;

typedef struct cOm183980 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take[7];               /* 0x600 */
    short partHpMax[7];                 /* 0x61C */
    short partHp[7];                    /* 0x62A */
    char unk638[0x654 - 0x638];
    unsigned char unk654[7];            /* 0x654 */
    unsigned char unk65B[7];            /* 0x65B */
    char unk662[0xDF0 - 0x662];
    cVec unkDF0;                        /* 0xDF0 */
    cVec unkE00;                        /* 0xE00 */
    char unkE10[0xE20 - 0xE10];
    char shadow[0x10];                  /* 0xE20 */
} cOm183980;

extern const cOm183980Faces D_00422D00;
extern short D_00422F70[7];
extern char D_005CAE50[];
extern char D_003C3FF8[];

extern void func_001851C0(void *arg0, unsigned int arg1);
extern void func_001852E8(void *arg0, unsigned int arg1);
extern void func_00185690(void *arg0, int arg1);
extern void func_00185A20(void *arg0, unsigned int arg1);
extern void func_00185CB8(void *arg0, int arg1);
extern void cOmBase_setDispMode(cOmBase *self, int mode);
extern void cOmBase_setDispModeLayers1E(cOmBase *self, int mode);
extern void func_00185910(void *arg0, int arg1);
extern void SetMeshLayerAndPlayEffect(void *arg0, int arg1);
extern void cOmBase_setDispModeLayers2E(cOmBase *self, int mode);
extern void espSys_effDataRegist(void *sys, int id, void *data);

static __inline__ void setVital(cOmBase *b, int n)
{
    b->hpMax = n;
    if (n >= b->hpMax) {
        b->hp = b->hpMax;
    } else {
        b->hp = n;
    }
}

static __inline__ void setPartHp(cOm183980 *self, unsigned int idx, short hp)
{
    if (idx < 7) {
        self->partHp[idx] = hp;
        self->partHpMax[idx] = hp;
    }
}

/* const int & parameter matches retail's C++ comparison temporary on the stack. */
static __inline__ int lessThan(int a, const int &b)
{
    return a < b;
}

static __inline__ cOmBase *getChild5(cOmBase *b)
{
    if (lessThan(5, b->partNum)) {
        return b->children[5];
    }
    return 0;
}

/* Initialize a seven-part destructible vehicle prop: damage-take boxes,
 * scroll-collision box, shadow, part HP table, initial display states,
 * effect data 0x298, and child 5 base position/rotation. */
__attribute__((section(".text.func_00183980")))
int func_00183980(cOm183980 *self)
{
    cVec baseSize;
    unsigned int i;

    func_001B6FB8(&self->base);
    cVec_set4(&baseSize, 2.2f, 1.8f, 5.0f, 1.0f);

    {
        cVec size;
        cVec ofs;
        cVec rot;

        {
            cVec_set4(&size, baseSize.x, baseSize.y, baseSize.z, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
            self->take[0] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[0] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[0], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[0]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x, baseSize.y, 1.5f, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, 1.75f, 1.0f);
            self->take[1] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[1] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[1], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[1]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x, baseSize.y, 1.2f, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, -1.9f, 1.0f);
            self->take[2] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[2] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[2], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[2]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, 0.5f, baseSize.y, 2.3f, 1.0f);
            cVec_set4(&ofs, -0.85f, 0.0f, -0.15f, 1.0f);
            self->take[3] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[3] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[3], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[3]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, 0.5f, baseSize.y, 2.3f, 1.0f);
            cVec_set4(&ofs, 0.85f, 0.0f, -0.15f, 1.0f);
            self->take[4] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[4] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[4], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[4]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x - 0.2f, 1.0f, 1.2f, 1.0f);
            cVec_set4(&ofs, 0.0f, 1.0f, 0.9f, 1.0f);
            self->take[5] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[5] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[5], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[5]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x - 0.2f, 1.0f, 1.7f, 1.0f);
            cVec_set4(&ofs, 0.0f, 1.0f, -0.5f, 1.0f);
            self->take[6] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[6] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[6], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[6]->flags |= 1;
            }
        }

        {
            cOm183980Faces faces;

            cVec_set4(&size, baseSize.x, 20.0f, baseSize.z, 1.0f);
            VU0_VADDX_XYZ_MEM(&size, 0, 0.1f);
            cVec_set4(&ofs, 0.0f, 10.0f, 0.0f, 1.0f);
            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            faces = D_00422D00;
            func_0012EAD8(D_005CAE50, self, self->base.mtx, &ofs, &rot, &size,
                          &faces.words[0], &faces.words[1], &faces.words[2],
                          &faces.words[3], &faces.words[4], &faces.words[5]);
        }
    }

    self->base.objFlags |= 0x10000;
    self->base.flags2 |= 0x1588;
    cObjBase_KageInit((struct cObjBase *)self, self->shadow, D_003C3FF8);
    {
        int n = D_00422F70[0];

        self->base.kageFlags |= 0x20000000;
        setVital(&self->base, n);
    }
    {
        unsigned int j;

        for (j = 0; j < 7; j++) {
            setPartHp(self, j, D_00422F70[j]);
        }
    }

    func_001851C0(self, 0);
    func_001852E8(self, 0);
    func_00185690(self, 0);
    func_00185A20(self, 0);
    func_00185CB8(self, 0);
    cOmBase_setDispMode(&self->base, 0);
    cOmBase_setDispModeLayers1E(&self->base, 0);
    func_00185910(self, 0);
    SetMeshLayerAndPlayEffect(self, 0);
    cOmBase_setDispModeLayers2E(&self->base, 0);

    for (i = 0; i < 7; i++) {
        self->unk654[i] = 0;
        self->unk65B[i] = 0;
    }

    espSys_effDataRegist(D_007419A0, 0x298, (void *)(*(int *)((char *)self->base.pack + 0xC) + (int)self->base.pack));

    if (getChild5(&self->base) != 0) {
        cVec tmp;
        cOmBase *c = getChild5(&self->base);

        cVec_set4(&tmp, c->mtxLocal[12], c->mtxLocal[13], c->mtxLocal[14], 1.0f);
        cVec_copy3(&self->unkDF0, &tmp);
        c = getChild5(&self->base);
        VU0_LQC2(4, &c->rot, 0);
        VU0_SQC2_MEM(4, &tmp, 0);
        cVec_copy3(&self->unkE00, &tmp);
    }

    return 1;
}

}
