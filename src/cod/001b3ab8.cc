/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cGrid.h"
#include "godhand/cOmBaseFn.h"

typedef struct cOmBoxFaces {
    cVec v[6];
} cOmBoxFaces;

typedef struct cOmB3AB8 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    unsigned int unk600;                /* 0x600 */
    int unk604;                         /* 0x604 */
    short unk608;                       /* 0x608 */
    short unk60A;                       /* 0x60A */
    float unk60C;                       /* 0x60C */
    int unk610;                         /* 0x610 */
    float unk614;                       /* 0x614 */
    float unk618;                       /* 0x618 */
    float unk61C;                       /* 0x61C */
    int unk620;                         /* 0x620 */
    float unk624;                       /* 0x624 */
    float unk628;                       /* 0x628 */
    float unk62C;                       /* 0x62C */
    int unk630;                         /* 0x630 */
    float unk634;                       /* 0x634 */
    int unk638;                         /* 0x638 */
    char unk63C[0x648 - 0x63C];
    int unk648;                         /* 0x648 */
    cCollisionScrollSolid *coll;        /* 0x64C */
    cDamageTake *take;                  /* 0x650 */
    cDamageGive *give0;                 /* 0x654 */
    cDamageGive *give1;                 /* 0x658 */
} cOmB3AB8;

extern char D_005CAE50[];
extern cOmBoxFaces D_00428718;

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

/* Initializes the breakable cylinder prop's take/give damage volumes, scroll
 * collision box, motion parameters, mesh layers, and detached debris parts. */
__attribute__((section(".text.func_001B3AB8")))
int func_001B3AB8(cOmB3AB8 *self)
{
    cVec size;
    int i;

    func_001B6FB8(&self->base);
    vec_set4(&size, 0.8f, 2.2f, 0.8f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
    if (self->take != 0) {
        cVec ofs;
        int frame[3];
        cOmBase *child;
        cVec rot;

        vec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        child = cOmBase_childAt(&self->base, frame, 0);
        vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->take,
                                          (const struct cMatrix *)child->mtx,
                                          &ofs, &rot, size.y, size.x * 0.7f);
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 1);
    }

    self->base.hpMax = 75;
    self->base.hp = 75;

    self->give0 = cDamageManage_CreateDamageGive(&D_00574380, 1, (struct cGameObj *)self);
    if (self->give0 != 0) {
        cVec ofs;
        cOmBase *child;

        vec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            int frame[3];
            child = cOmBase_childAt(&self->base, frame, 0);
        }
        {
            cVec rot;

            vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->give0,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &rot, size.y, size.x * 1.8f);
        }
        self->give0->kind = 0x3E;
        self->give0->power = 20;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give0, 0);
        {
            cDamageGive *g = self->give0;
            g->unk44 = 0xF0;
            g->unk40 = 0;
        }
    }

    self->give1 = cDamageManage_CreateDamageGive(&D_00574380, 0, (struct cGameObj *)self);
    if (self->give1 != 0) {
        cVec ofs;
        cOmBase *child;

        vec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            int frame[3];
            child = cOmBase_childAt(&self->base, frame, 0);
        }
        {
            cVec rot;

            vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            cDamageUnit_AddDamageCollCylinder((cDamageUnit *)self->give1,
                                              (const struct cMatrix *)child->mtx,
                                              &ofs, &rot, size.y, size.x * 1.8f);
        }
        self->give1->kind = 0x2F;
        self->give1->power = 20;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give1, 0);
        {
            cDamageGive *g = self->give1;
            g->unk44 = 0xF0;
            g->unk40 = 0;
        }
    }

    {
        cVec ofs;
        cVec rot;
        cOmBoxFaces faces;
        int frame[3];
        cOmBase *child;

        vec_set4(&ofs, 0.0f, size.y * 0.5f, 0.0f, 1.0f);
        vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        faces = D_00428718;
        child = cOmBase_childAt(&self->base, frame, 0);
        self->coll = func_0012EAD8(D_005CAE50, self, child->mtx, &ofs, &rot, &size,
                                   &faces.v[0], &faces.v[1], &faces.v[2],
                                   &faces.v[3], &faces.v[4], &faces.v[5]);
    }

    self->base.flags2 |= 0x108;
    self->unk604 = 0;
    self->unk608 = 0;
    self->unk60A = 0;
    self->unk60C = 0.06666667f;
    self->unk610 = 0;
    self->unk614 = 0.0044444446f;
    self->unk618 = 0.0044444446f;
    self->unk61C = 0.62831855f;
    self->unk620 = 0;
    self->unk624 = 0.0418879f;
    self->unk628 = 0.0418879f;
    self->unk62C = 90.0f;
    self->unk630 = 0;
    self->unk634 = 150.0f;
    self->unk638 = 0;
    self->base.mode = 0;
    self->base.phase = 0;
    self->base.step = 0;
    self->unk648 = 0;
    self->unk600 |= 4;

    cOmBase_setMeshDispFromLayer(&self->base, 0, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 0);

    for (i = 1; i < 8 && self->base.partNum != i; i++) {
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_LOCAL;
        childAtRange(&self->base, i, 0)->partFlags |= CPARTS_NO_PARENT;
    }

    return 1;
}

}
