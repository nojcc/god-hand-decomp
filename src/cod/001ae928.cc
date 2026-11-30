/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cScrSpriteDraw.h"

typedef struct cOmAE928 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cDamageTake *take;                  /* 0x600 */
    char unk604[0x8];
    float child1AnchorY;                /* 0x60C */
    char unk610[0x980 - 0x610];
    int unk980;                         /* 0x980 */
    char unk984[0xAF0 - 0x984];
    unsigned char unkAF0;               /* 0xAF0 */
    char unkAF1[3];
    int unkAF4;                         /* 0xAF4 */
} cOmAE928;

extern unsigned char D_00747A50[];
extern cVec D_00747B00;

static __inline__ void vec_set4(cVec *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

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

/* Initializes the object's cylindrical damage-take volume, stage-scaled HP,
 * solid collision sphere, mesh layers, detached debris parts, and child anchors. */
__attribute__((section(".text.func_001AE928")))
int func_001AE928(cOmAE928 *self)
{
    float radius;
    float scale;
    int n;
    int i;

    func_001B6FB8(&self->base);
    radius = 0.5f;
    {
        cVec ofs;

        vec_set4(&ofs, 0.0f, -1.0f, 0.0f, 1.0f);
        self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 1);
        if (self->take != 0) {
            int frame[3];
            cOmBase *child = cOmBase_childAt(&self->base, frame, 0);

            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->take,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &D_00747B00, 2.2f - radius, 0.5f);
            self->take->flags |= 1;
            cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
        }

        switch (D_00747A50[1]) {
        default:
        case 1: scale = 1.0f; break;
        case 2: scale = 1.3f; break;
        case 3: scale = 1.6f; break;
        case 4: scale = 2.0f; break;
        case 5: scale = 2.3f; break;
        case 6: scale = 2.6f; break;
        case 7: scale = 3.0f; break;
        case 8: scale = 3.3f; break;
        }
        n = func_0031ED08(scale * 140.0f);
        self->base.hpMax = n;
        if (n < self->base.hpMax) {
            self->base.hp = n;
        } else {
            self->base.hp = self->base.hpMax;
        }

        {
            cCollisionSolidManage *solid = &D_00462FC0;
            int frame[3];
            cOmBase *child;
            cVec sphereOfs;

            cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 1, 0.3f);
            child = cOmBase_childAt(&self->base, frame, 0);
            vec_set4(&sphereOfs, 0.0f, radius + ofs.y, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &sphereOfs, 0.5f);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 3, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);

    for (i = 2; i < 9 && self->base.partNum != i; i++) {
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    self->base.flags2 |= 0x3188;
    if (self->take != 0) {
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
    }

    self->unk980 = 0;
    self->unkAF0 = 0;
    if (childAtRange(&self->base, 1, 0) != 0) {
        self->child1AnchorY = childAtRange(&self->base, 1, 0)->anchor->y;
        childAtRange(&self->base, 1, 0)->anchor->y -= 0.4f;
    }
    {
        int frame[3];

        if (cOmBase_childAt(&self->base, frame, 0) != 0) {
            cOmBase_childAt(&self->base, frame, 0)->anchor->y -= 2.4f;
        }
    }

    self->unkAF4 = 0;
    self->base.objFlags |= 2;
    return 1;
}

}
