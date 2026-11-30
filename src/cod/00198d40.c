/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/vu0.h"

typedef struct cOm198D40Param {
    char unk00[0x2C];
    unsigned char type;                 /* 0x2C */
} cOm198D40Param;

typedef struct cOm198D40 {
    cOmBase base;                       /* 0x000 */
    cOm198D40Param *setParam;           /* 0x5E0 */
    char unk5E4[0x600 - 0x5E4];
    cDamageTake *take;                  /* 0x600 */
} cOm198D40;

extern void func_001BFB28(void *a0);

/* Initialize a scaled breakable prop: select target dimensions by setParam->type,
 * create its damage-take box, set HP to 1, compute base scale, and finish setup. */
__attribute__((section(".text.func_00198D40")))
int func_00198D40(cOm198D40 *self)
{
    cVec targetSize;
    cVec origSize;
    cVec hitSize;
    cVec pos;
    cVec rot;

    func_001B6FB8(&self->base);

    cVec_set4(&targetSize, 2.0f, 1.2f, 0.2f, 1.0f);
    VU0_LQC2_SQC2_MEM(4, &origSize, &targetSize);

    if (self->setParam != 0) {
        switch (self->setParam->type) {
        case 0:
            break;
        case 1:
            targetSize.x = 1.0f;
            targetSize.y = 1.4f;
            targetSize.z = 0.2f;
            break;
        case 2:
            targetSize.x = 0.9f;
            targetSize.y = 0.9f;
            targetSize.z = 0.2f;
            break;
        }
    }

    cVec_set4(&hitSize, origSize.x, origSize.y, origSize.z, 1.0f);
    cVec_set4(&pos, 0.0f, hitSize.y * -0.5f, 0.0f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
    if (self->take != 0) {
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        func_001FD9D8((cDamageUnit *)self->take, (const struct cMatrix *)self->base.mtx, &pos, &rot, &hitSize);
    }

    self->base.hpMax = 1;
    self->base.hp = 1;

    {
        VU0_SQC2_VF0_MEM(&rot, 0);
        rot.x = targetSize.x / origSize.x;
        rot.y = targetSize.y / origSize.y;
        rot.z = targetSize.z / origSize.z;
        rot.w = 1.0f;
        cVec_copy3(&self->base.scale, &rot);
    }

    func_001BFB28(&self->base);
    return 1;
}
