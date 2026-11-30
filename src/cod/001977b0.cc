/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmEffSlots.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cDamageManage.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

extern const cOmPartGroup D_00424FE0[4];
extern void CopyVec3ToField30_147C40(void *mtx, void *src);

static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }
static __inline__ int groupFirst(int g) { return D_00424FE0[g].first; }

static __inline__ long inRange(const int &v, const int &lo, const int &hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

static __inline__ cOmBase *childAtRange(cOmBase *b, const int &idx, int lo)
{
    if (inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void vec_set4(cVec *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* Initialise a single-support breakable structure (variant B): damage give/take
 * boxes, layer visibility, debris part flags, and group-3 offsets relative to group 1. */
__attribute__((section(".text.func_001977B0")))
int func_001977B0(cOmEffSlots *self)
{
    int g, i;
    unsigned int n, k;

    func_001B6FB8(&self->base);
    {
        cVec size;
        cVec ofs;

        vec_set4(&size, 2.25f, 0.5f, 7.75f, 1.0f);
        vec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (cGameObj *)self);
        if (self->give != 0) {
            cOmBase *child = childAtRange(&self->base, groupFirst(1), 0);
            {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->give, (const struct cMatrix *)child->mtx, &ofs, &rot, &size);
                self->give->kind = 0x53;
                self->give->power = 10;
                cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
            }
        }
        {
            cVec size;
            cVec ofs;

            vec_set4(&size, 0.4f, 3.75f, 0.4f, 1.0f);
            vec_set4(&ofs, -2.0f, 0.0f, 3.45f, 1.0f);
            self->take = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            if (self->take != 0) {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take, (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take->flags |= 1;
            }
        }
    }
    self->unk9D8 = 1;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    for (g = 2; g < 4; g++) {
        for (i = D_00424FE0[g].first; i < D_00424FE0[g].first + D_00424FE0[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }
    {
        cVec base;

        n = D_00424FE0[3].num;
        VU0_SQC2_VF0_MEM(&base, 0);
        ForwardVec3At30_147C60(&base, childAtRange(&self->base, groupFirst(1), 0)->mtxLocal);
        for (k = 0; k < n; k++) {
            cOmBase *child = childAtRange(&self->base, D_00424FE0[3].first + k, 0);
            {
                cVec pos;
                cVec ret;
                cVec diff;

                VU0_SQC2_VF0_MEM(&pos, 0);
                ForwardVec3At30_147C60(&pos, child->mtxLocal);
                VU0_ZERO_VSUB_XYZ_TO(&diff, 0, &pos, &base);
                VU0_LQC2(4, &diff, 0);
                VU0_SQC2_MEM(4, &ret, 0);
                pos.x = ret.x;
                pos.y = ret.y;
                pos.z = ret.z;
                CopyVec3ToField30_147C40(child->mtxLocal, &pos.x);
            }
        }
    }
    return 1;
}

}
