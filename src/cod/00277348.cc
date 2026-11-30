/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cModelFn.h"
#include "godhand/motion.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cCollisionSolid.h"

typedef struct cEmSpawnParam {
    char unk00[0x28];
    int emNo;                           /* 0x28 */
} cEmSpawnParam;

typedef struct cEmNpc {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x617 - 0x5AC];
    unsigned char unk617;               /* 0x617 */
    char unk618[0x670 - 0x618];
    cDamageTake *bodyHit;               /* 0x670 */
    int hitSphere;                      /* 0x674 */
    char unk678[0x1564 - 0x678];
    float gravity;                      /* 0x1564 */
    float fallVel;                      /* 0x1568 */
} cEmNpc;

extern int func_00277F80(cEmNpc *self);
extern void func_0028EBF0(cEmNpc *self, cEmSpawnParam *param, void *arg2);

static __inline__ void npc_setHp(cEmNpc *self, short hp)
{
    self->hp = self->hpMax = hp;
}

static __inline__ void npc_setState(cEmNpc *self, unsigned char mode, unsigned char phase,
                                    unsigned char step, unsigned char stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = step;
    self->stepArg = stepArg;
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

static __inline__ cOmBase *childAt(cOmBase *b, int idx)
{
    if (inRange(idx, 0, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void vec_set3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

/* Initialize the derived NPC enemy: load its model and motion, solve its
 * initial pose, attach a damage-take sphere to child 1 (unless emNo == 0x230),
 * register a solid collision sphere, and set its fall parameters. */
__attribute__((section(".text.func_00277348")))
int func_00277348(cEmNpc *self, cEmSpawnParam *param, void *arg2)
{
    int res;

    self->emNo = param->emNo;
    if (func_00277F80(self) == 0) {
        return 0;
    }
    func_0028EBF0(self, param, arg2);
    npc_setState(self, 0, 1, 0, 0);
    res = EM_RES(self);
    func_002A8578(self, EM_RES_REC(res, 0x54), EM_RES_REC(res, 0x58), 0, 0.0f, 0, 0);
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->ik, self);
    cModel_calcWorldParts((cModel *)self);
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    cParts_setRotationOrder((char *)self, 4);
    npc_setHp(self, 1);
    self->bodyHit = 0;
    if (self->emNo != 0x230) {
        cOmBase *child;

        self->bodyHit = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
        child = childAt((cOmBase *)self, 1);
        cVec zero;

        vec_set3(&zero, 0.0f, 0.0f, 0.0f);
        self->hitSphere = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->bodyHit,
            (const struct cMatrix *)child->mtx, &zero, 0.25f);
    }
    cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
    {
        cVec ofs;

        ofs.x = 0.0f;
        ofs.y = 0.5f;
        ofs.z = 0.0f;
        ofs.w = 1.0f;
        cCollisionSolidManage_CreateSphere(&D_00462FC0, (cGameObj *)self,
            (const struct cMatrix *)self->mtx, &ofs, 0.5f);
    }
    self->unk617 = 1;
    self->gravity = 0.02f;
    self->fallVel = 0.0f;
    return 1;
}

}
