/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBaseFn.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"

typedef struct cOmCylBreak {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x22];
    short timer;                        /* 0x602 */
    cDamageTake *bodyHit;               /* 0x604 */
} cOmCylBreak;

static __inline__ void vec_set3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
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

/* Initialize the breakable cylinder prop: create its cylindrical damage-take
 * volume, show layer 0 and hide layer 0x40, set the 30-frame timer, and mark
 * up to 9 child debris parts detached from local/parent transforms. */
__attribute__((section(".text.func_00192270")))
int func_00192270(cOmCylBreak *self)
{
    cVec size;
    int i;

    func_001B6FB8(&self->base);
    vec_set3(&size, 2.74f, 2.36f, 0.274f);
    {
        cVec cyl;
        cVec ofs;

        vec_set3(&cyl, size.x, size.y, size.z);
        vec_set3(&ofs, 0.0f, size.y * 0.5f, 0.0f);
        self->bodyHit = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
        if (self->bodyHit != 0) {
            cVec rot;

            vec_set3(&rot, 0.0f, 0.0f, 0.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->bodyHit,
                (const struct cMatrix *)self->base.mtx, &ofs, &rot, cyl.y, cyl.x * 0.5f);
        }
    }

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);
    self->timer = 30;

    for (i = 1; i < 10 && self->base.partNum != i; i++) {
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    return 1;
}

}
