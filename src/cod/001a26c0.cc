/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cOmEffSlots.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

typedef struct cOm1A26C0 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take[2];               /* 0x600 */
    char unk608[0xD9A - 0x608];
    short unkD9A;                       /* 0xD9A */
    short unkD9C;                       /* 0xD9C */
} cOm1A26C0;

extern const cOmPartGroup D_00427040[6];

extern void CopyVec3ToField30_147C40(void *mtx, void *src);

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

/* Initialize a two-section breakable prop: two damage-take boxes, initial layer
 * visibility, debris part flags (groups 3..5), and relative group-5 part offsets. */
__attribute__((section(".text.func_001A26C0")))
int func_001A26C0(cOm1A26C0 *self)
{
    func_001B6FB8(&self->base);

    {
        cVec hitSize;
        cVec pos0;
        cVec pos1;
        cDamageManage *dm = &D_00574380;

        cVec_set4(&hitSize, 2.2f, 3.5f, 2.8f, 1.0f);
        cVec_set4(&pos0, -1.109f, 0.0f, 0.0f, 1.0f);
        cVec_set4(&pos1, 1.082f, 0.0f, 0.0f, 1.0f);

        self->take[0] = cDamageManage_CreateDamageTake(dm, (struct cGameObj *)self, 2);
        self->take[1] = cDamageManage_CreateDamageTake(dm, (struct cGameObj *)self, 2);
        if (self->take[0] != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8((cDamageUnit *)self->take[0], (const struct cMatrix *)self->base.mtx, &pos0, &rot, &hitSize);
        }
        if (self->take[1] != 0) {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            func_001FD9D8((cDamageUnit *)self->take[1], (const struct cMatrix *)self->base.mtx, &pos1, &rot, &hitSize);
        }
    }

    self->unkD9A = 1;
    self->unkD9C = 1;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);

    {
        int i;

        for (i = 3; i < 6; i++) {
            int j;

            for (j = D_00427040[i].first;
                 j < D_00427040[i].first + D_00427040[i].num && j < getPartNum(&self->base);
                 j++) {
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_LOCAL;
                childAtRange(&self->base, j, 0)->partFlags |= CPARTS_NO_PARENT;
            }
        }
    }

    {
        cVec basePos;
        unsigned int count;
        unsigned int k;

        count = D_00427040[5].num;
        VU0_SQC2_VF0_MEM(&basePos, 0);
        ForwardVec3At30_147C60(&basePos, (float *)childAtRange(&self->base, D_00427040[2].first, 0));

        for (k = 0; k < count; k++) {
            cOmBase *part = childAtRange(&self->base, D_00427040[5].first + k, 0);
            cVec partPos;
            cVec diff;
            cVec tmp;

            VU0_SQC2_VF0_MEM(&partPos, 0);
            ForwardVec3At30_147C60(&partPos, (float *)part);
            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &partPos, &basePos);
            VU0_LQC2_SQC2_MEM(4, &diff, &tmp);
            partPos.x = diff.x;
            partPos.y = diff.y;
            partPos.z = diff.z;
            CopyVec3ToField30_147C40(part, &partPos);
        }
    }

    return 1;
}

}
