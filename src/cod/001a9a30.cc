/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cGrid.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmBaseFn.h"

typedef struct cOmBoxFaces {
    cVec v[6];
} cOmBoxFaces;

typedef struct cOmA9A30 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageTake *take;                  /* 0x604 */
    cDamageGive *give;                  /* 0x608 */
    cCollisionScrollSolid *coll0;       /* 0x60C */
    cCollisionScrollSolid *coll1;       /* 0x610 */
    cCollisionScrollSolid *coll2;       /* 0x614 */
    int takeId;                         /* 0x618 */
    int giveSphereId;                   /* 0x61C */
    int giveBoxId;                      /* 0x620 */
    char unk624[0x9A0 - 0x624];
    int unk9A0;                         /* 0x9A0 */
    int unk9A4;                         /* 0x9A4 */
    char unk9A8[0x9EC - 0x9A8];
    int ef0a;                           /* 0x9EC */
    int ef0b;                           /* 0x9F0 */
    int ef1a;                           /* 0x9F4 */
    int ef1b;                           /* 0x9F8 */
} cOmA9A30;

extern char D_005CAE50[];
extern cOmBoxFaces D_00427BF0;

static __inline__ void vec_set4(cVec *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* Initializes the breakable prop's take/give damage volumes, solid collision
 * sphere, three scroll collision boxes, HP/flags, and idle effects. */
__attribute__((section(".text.func_001A9A30")))
int func_001A9A30(cOmA9A30 *self)
{
    cVec baseSize;
    cVec boxSize;
    cVec boxOfs;
    cVec zeroRot;

    func_001B6FB8(&self->base);
    vec_set4(&baseSize, 4.0f, 5.0f, 5.0f, 1.0f);
    vec_set4(&boxSize, baseSize.x, baseSize.y, baseSize.z, 1.0f);
    vec_set4(&boxOfs, 0.0f, -2.5f, boxSize.z * 0.5f, 1.0f);

    self->base.drawPrio = 0;
    self->unk9A0 = 0;
    self->unk9A4 = 0;
    self->base.drawKind = 1;
    self->base.id = 0xD;
    vec_set4(&zeroRot, 0.0f, 0.0f, 0.0f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 1);
    if (self->take != 0) {
        int frame[3];
        cOmBase *child = cOmBase_childAt(&self->base, frame, 4);
        cVec rot;

        vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        self->takeId = func_001FD9D8((cDamageUnit *)self->take,
                                     (const struct cMatrix *)child->mtx,
                                     &boxOfs, &rot, &boxSize);
        self->take->flags |= 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->take, 0);
    }

    self->give = cDamageManage_CreateDamageGive(&D_00574380, 2, (struct cGameObj *)self);
    if (self->give != 0) {
        cOmBase *child;

        {
            int frame[3];
            child = cOmBase_childAt(&self->base, frame, 10);
        }
        {
            cVec spOfs;

            vec_set4(&spOfs, 0.0f, 0.0f, 1.5f, 1.0f);
            self->giveSphereId = cDamageUnit_AddDamageCollSphere(
                (cDamageUnit *)self->give, (const struct cMatrix *)child->mtx,
                &spOfs, 2.0f);
        }
        {
            int frame[3];
            child = cOmBase_childAt(&self->base, frame, 4);
        }
        {
            cVec rot;

            vec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            self->giveBoxId = func_001FD9D8((cDamageUnit *)self->give,
                                            (const struct cMatrix *)child->mtx,
                                            &boxOfs, &rot, &boxSize);
        }
        self->give->kind = 0x52;
        self->give->power = 20;
        self->give->flags |= 1;
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 0);
    }

    {
        cCollisionSolidManage *solid = &D_00462FC0;
        cOmBase *child;

        cCollisionSolidManage_CreateUnit(solid, (struct cGameObj *)self, 0, 1.0f);
        {
            int frame[3];
            child = cOmBase_childAt(&self->base, frame, 10);
        }
        {
            cVec spOfs;

            vec_set4(&spOfs, 0.0f, 0.5f, 0.0f, 1.0f);
            cCollisionSolidManage_CreateSphere(solid, (struct cGameObj *)self,
                                               (const struct cMatrix *)child->mtx,
                                               &spOfs, 2.0f);
        }
    }
    cCollisionSolidManage_SetActive(&D_00462FC0, (struct cGameObj *)self, 1);

    {
        cVec c0;
        cVec c1;
        cVec c2;
        cVec csize;
        cOmBoxFaces faces;
        float *mtx;

        vec_set4(&c0, 0.0f, 0.0f, 10.0f, 1.0f);
        vec_set4(&c1, 0.0f, 0.0f, 15.0f, 1.0f);
        vec_set4(&c2, 0.0f, 0.0f, 20.0f, 1.0f);
        vec_set4(&csize, 3.0f, 5.5f, 3.0f, 1.0f);
        faces = D_00427BF0;
        mtx = self->base.mtx;

        self->coll0 = func_0012EAD8(D_005CAE50, self, mtx, &c0, &zeroRot, &csize,
                                    &faces.v[0], &faces.v[1], &faces.v[2],
                                    &faces.v[3], &faces.v[4], &faces.v[5]);
        self->coll1 = func_0012EAD8(D_005CAE50, self, mtx, &c1, &zeroRot, &csize,
                                    &faces.v[0], &faces.v[1], &faces.v[2],
                                    &faces.v[3], &faces.v[4], &faces.v[5]);
        self->coll2 = func_0012EAD8(D_005CAE50, self, mtx, &c2, &zeroRot, &csize,
                                    &faces.v[0], &faces.v[1], &faces.v[2],
                                    &faces.v[3], &faces.v[4], &faces.v[5]);
    }

    self->coll0->flags = (int)self->coll0->flags & ~1;
    self->coll1->flags = (int)self->coll1->flags & ~1;
    self->coll2->flags = (int)self->coll2->flags & ~1;
    self->base.hpMax = 200;
    self->base.hp = 200;
    self->base.objFlags |= 0x10000;
    self->base.flags2 &= ~0x40;
    self->base.flags2 |= 0x1588;

    if (self->ef0a != 0x4E2 && self->ef0b != 0x101) {
        SetEffect(self->ef0a, self->ef0b, (cObj *)self, 0, 3, EFFECT_FOLLOW_OWNER);
    }
    if (self->ef1a != 0x4E2 && self->ef1b != 0x101) {
        SetEffect(self->ef1a, self->ef1b, (cObj *)self, 0, 0xB, (cObj *)self);
    }

    self->base.mode = 0;
    self->base.phase = 4;
    self->base.step = 0;
    self->base.stepArg = 0;
    return 1;
}

}
