/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cOmEffSlots.h"

typedef struct cOm19AF80 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take;                  /* 0x600 */
} cOm19AF80;

extern const cOmPartGroup D_004258D8[4];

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

/* Initialize a breakable prop: damage-take box, 1 HP, layer visibility
 * (0..1 on, 0x40..0x41 off), and debris part flags for groups 2..3. */
__attribute__((section(".text.func_0019AF80")))
int func_0019AF80(cOm19AF80 *self)
{
    cVec baseSize;

    func_001B6FB8(&self->base);

    cVec_set4(&baseSize, 1.2f, 2.0f, 1.2f, 1.0f);
    {
        cVec hitSize;
        cVec pos;

        cVec_set4(&hitSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
        cVec_set4(&pos, 0.0f, 0.0f, 0.0f, 1.0f);
        self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        if (self->take != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8((cDamageUnit *)self->take, (const struct cMatrix *)self->base.mtx, &pos, &rot, &hitSize);
        }
    }

    self->base.hpMax = 1;
    self->base.hp = 1;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);

    {
        int i;

        for (i = 2; i < 4; i++) {
            int j;

            for (j = D_004258D8[i].first;
                 j < D_004258D8[i].first + D_004258D8[i].num && j < getPartNum(&self->base);
                 j++) {
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_LOCAL;
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_PARENT;
            }
        }
    }

    return 1;
}

}
