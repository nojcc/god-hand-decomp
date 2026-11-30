/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cOmEffSlots.h"

typedef struct cOm176D60 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *partHit[2];            /* 0x600 */
    cDamageGive *bodyHit;               /* 0x608 */
    char unk60C[0xD38 - 0x60C];
    short partHp[2];                    /* 0xD38 */
} cOm176D60;

extern const cOmPartGroup D_004213A0[6];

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

/* Initialize a two-support breakable structure: damage give/take boxes,
 * layer visibility, part calculation, and debris part flags. */
__attribute__((section(".text.func_00176D60")))
int func_00176D60(cOm176D60 *self)
{
    int g;
    int i;

    func_001B6FB8(&self->base);
    {
        cVec giveSize;
        cVec giveOfs;

        cVec_set4(&giveSize, 7.5f, 0.4f, 2.0f, 1.0f);
        cVec_set4(&giveOfs, 0.0f, -0.2f, 0.0f, 1.0f);

        self->bodyHit = cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
        if (self->bodyHit != 0) {
            cOmBase *child = childAtRange(&self->base, D_004213A0[2].first, 0);
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8((cDamageUnit *)self->bodyHit,
                          (const struct cMatrix *)child->mtx,
                          &giveOfs, &rot, &giveSize);
            self->bodyHit->kind = 0x53;
            self->bodyHit->power = 10;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->bodyHit, 0);
        }

        {
            cVec takeSize;
            cVec takeOfs0;
            cVec takeOfs1;

            cVec_set4(&takeSize, 0.3f, 3.0f, 0.3f, 1.0f);
            cVec_set4(&takeOfs0, 0.0f, 0.0f, 0.0f, 1.0f);
            cVec_set4(&takeOfs1, 0.0f, 0.0f, 0.0f, 1.0f);

            self->partHit[0] = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
            self->partHit[1] = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);

            if (self->partHit[0] != 0) {
                cOmBase *child = childAtRange(&self->base, D_004213A0[0].first, 0);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->partHit[0],
                              (const struct cMatrix *)child->mtx,
                              &takeOfs0, &rot, &takeSize);
                self->partHit[0]->flags |= 1;
            }
            if (self->partHit[1] != 0) {
                cOmBase *child = childAtRange(&self->base, D_004213A0[1].first, 0);
                cVec rot;

                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->partHit[1],
                              (const struct cMatrix *)child->mtx,
                              &takeOfs1, &rot, &takeSize);
                self->partHit[1]->flags |= 1;
            }
        }
    }

    self->partHp[0] = 1;
    self->partHp[1] = 1;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);
    cModel_calcParts((struct cModel *)self);

    for (g = 3; g < 6; g++) {
        for (i = D_004213A0[g].first; i < D_004213A0[g].first + D_004213A0[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }

    return 1;
}

}
