/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cModel.h"
#include "godhand/cOm1f.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/espSys.h"

typedef struct cOm194080 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageTake *take;                  /* 0x604 */
    cDamageGive *give;                  /* 0x608 */
    int takeId;                         /* 0x60C */
    int giveId;                         /* 0x610 */
} cOm194080;

extern void cOm1f_changeSetType(cOm1f *self, int type);
extern void espSys_effDataRegist(void *self, int id, void *data);

static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }

/* const int & parameters match retail's C++ inRange template temporaries. */
static __inline__ long inRange(const int &v, const int &lo, const int &hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Initialize cOm1f: damage give/take boxes, solid collision sphere, layer 0x42
 * visibility, child part flags (3..8), initial setType 0, and effect 0x177. */
__attribute__((section(".text.func_00194080")))
int func_00194080(cOm194080 *self)
{
    cVec baseSize;

    func_001B6FB8(&self->base);
    cVec_set4(&baseSize, 2.2f, 2.5f, 2.2f, 1.0f);

    {
        cVec giveSize;
        cVec ofs;

        cVec_set4(&giveSize, baseSize.x - 0.1f, baseSize.y, baseSize.z - 0.1f, 1.0f);
        cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);

        self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
        if (self->give != 0) {
            int frame[3];
            cOmBase *child = cOmBase_childAt(&self->base, frame, 2);
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            self->giveId = func_001FD9D8((cDamageUnit *)self->give,
                                         (const struct cMatrix *)child->mtx,
                                         &ofs, &rot, &giveSize);
            self->give->kind = 0x54;
            self->give->power = 9999;
            self->give->flags |= 1;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
        }

        {
            cVec takeSize;

            cVec_set4(&takeSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
            self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
            if (self->take != 0) {
                int frame[3];
                cOmBase *child = cOmBase_childAt(&self->base, frame, 2);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                self->takeId = func_001FD9D8((cDamageUnit *)self->take,
                                             (const struct cMatrix *)child->mtx,
                                             &ofs, &rot, &takeSize);
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
            }
        }
    }

    self->base.hpMax = 120;
    self->base.hp = 120;
    {
        cCollisionSolidManage *solid = &D_00462FC0;
        float rad = baseSize.x * 0.5f + 0.3f;
        cOmBase *child;

        cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 0, 0.3f);
        {
            int frame[3];

            child = cOmBase_childAt(&self->base, frame, 2);
        }
        {
            cVec sphereOfs;

            cVec_set4(&sphereOfs, 0.0f, 1.0f, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &sphereOfs, rad);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);
    {
        int i;

        for (i = 3; i < 9 && getPartNum(&self->base) != i; i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }

    self->base.objFlags |= 0x10000;
    self->base.flags2 = (self->base.flags2 & ~0x40) | 0x1188;
    cOm1f_changeSetType((cOm1f *)self, 0);
    {
        char *pack = (char *)self->base.pack;

        espSys_effDataRegist(D_007419A0, 0x177, (void *)(*(int *)(pack + 0xC) + (int)pack));
    }
    SetEffect(1, 1, (cObj *)self, 0, 1, (cObj *)-1);
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
    return 1;
}

}
