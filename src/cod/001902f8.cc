/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"

typedef struct cOmPartGroup {
    unsigned char first;
    unsigned char num;
} cOmPartGroup;

typedef struct cOmBreakFour {
    cOmBase base;               /* 0x000 */
    char unk5E0[0x20];
    cDamageTake *take[4];       /* 0x600 */
    cDamageGive *give;          /* 0x610 */
    char unk614[0x974];
    short unkF88[4];            /* 0xF88 */
} cOmBreakFour;

extern const cOmPartGroup D_00424010[10];
extern void CopyVec3ToField30_147C40(void *mtx, void *src);

static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }
static __inline__ int groupFirst(int g) { return D_00424010[g].first; }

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

/* Initialise a four-support breakable structure: damage give/take boxes, layer
 * visibility, debris part flags, and group-9 local offsets relative to group 4. */
__attribute__((section(".text.func_001902F8")))
int func_001902F8(cOmBreakFour *self)
{
    int g, i;
    unsigned int n, k;

    func_001B6FB8(&self->base);
    {
        cVec size;
        cVec ofs;

        vec_set4(&size, 3.0f, 0.5f, 8.0f, 1.0f);
        vec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (cGameObj *)self);
        if (self->give != 0) {
            cOmBase *child = childAtRange(&self->base, groupFirst(4), 0);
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
            cVec ofs0;
            cVec ofs1;
            cVec ofs2;
            cVec ofs3;

            vec_set4(&size, 0.3f, 2.0f, 0.3f, 1.0f);
            vec_set4(&ofs0, -2.66f, 0.34f, 1.765f, 1.0f);
            vec_set4(&ofs1, -2.66f, 0.34f, -0.028f, 1.0f);
            vec_set4(&ofs2, -2.66f, 0.34f, -1.86f, 1.0f);
            vec_set4(&ofs3, -2.66f, 0.34f, -3.73f, 1.0f);
            self->take[0] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            self->take[1] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            self->take[2] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            self->take[3] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 2);
            if (self->take[0] != 0) {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[0], (const struct cMatrix *)self->base.mtx, &ofs0, &rot, &size);
                self->take[0]->flags |= 1;
            }
            if (self->take[1] != 0) {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[1], (const struct cMatrix *)self->base.mtx, &ofs1, &rot, &size);
                self->take[1]->flags |= 1;
            }
            if (self->take[2] != 0) {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[2], (const struct cMatrix *)self->base.mtx, &ofs2, &rot, &size);
                self->take[2]->flags |= 1;
            }
            if (self->take[3] != 0) {
                cVec rot;

                vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[3], (const struct cMatrix *)self->base.mtx, &ofs3, &rot, &size);
                self->take[3]->flags |= 1;
            }
        }
    }
    self->unkF88[0] = 1;
    self->unkF88[1] = 1;
    self->unkF88[2] = 1;
    self->unkF88[3] = 1;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 3, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 4, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x41, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x42, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x43, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x44, 0);
    for (g = 5; g < 10; g++) {
        for (i = D_00424010[g].first; i < D_00424010[g].first + D_00424010[g].num && i < getPartNum(&self->base); i++) {
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
            childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
        }
    }
    {
        cVec base;

        n = D_00424010[9].num;
        VU0_SQC2_VF0_MEM(&base, 0);
        ForwardVec3At30_147C60(&base, childAtRange(&self->base, groupFirst(4), 0)->mtxLocal);
        for (k = 0; k < n; k++) {
            cOmBase *child = childAtRange(&self->base, D_00424010[9].first + k, 0);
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
