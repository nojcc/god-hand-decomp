/* sn-2.95.3-136. Measurement copy of src/cod/00208858.c for the cEm00 0x670 issue: the five
 * sphere ids stored one by one, as named fields would be written, instead of the loop. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cDamageManage.h"
#include "godhand/cEm00.h"
#include "godhand/player.h"

extern void NoOp_208260(void *self);
extern void func_002714B0(void *self);
extern void cOmBase_dieCommon(void *self);

typedef struct cEm00GiveSlot {
    cDamageGive *give;
    int id;
} cEm00GiveSlot;

typedef struct cEm00ExitObj {
    char pad000[0x670];
    cEm00GiveSlot give[5];      /* 0x670..0x697 */
    cDamageTake *take;          /* 0x698 */
    int takeId[5];              /* 0x69C..0x6AF */
    char pad6B0[0x3C];
    void *om6EC;                /* 0x6EC */
    void *om6F0;                /* 0x6F0 */
    void *om6F4;                /* 0x6F4 */
    void *om6F8;                /* 0x6F8 */
    void *om6FC;                /* 0x6FC */
    void *om700;                /* 0x700 */
    void *om704;                /* 0x704 */
    void *om708;                /* 0x708 */
    void *om70C;                /* 0x70C */
    char pad710[0x20];
    void *om730;                /* 0x730 */
    void *om734;                /* 0x734 */
    void *om738;                /* 0x738 */
    void *obj73C;               /* 0x73C */
    void *obj740;               /* 0x740 */
    void *obj744;               /* 0x744 */
    void *obj748;               /* 0x748 */
    void *obj74C;               /* 0x74C */
    void *obj750;               /* 0x750 */
    void *arr754[2];            /* 0x754 */
    char pad75C[0x1208];
    void *obj1964;              /* 0x1964 */
    void *obj1968;              /* 0x1968 */
    void *obj196C;              /* 0x196C */
    void *obj1970;              /* 0x1970 */
    void *obj1974;              /* 0x1974 */
} cEm00ExitObj;

__attribute__((section(".text.func_00208858")))
void func_00208858(cEm00ExitObj *self)
{
    int i;

    NoOp_208260(self);
    func_002714B0(self);
    if (ClearAndResetFields_1FE278(&D_00574380, self->take) != 0) {
        self->take = 0;
        self->takeId[4] = -1;
        self->takeId[3] = -1;
        self->takeId[2] = -1;
        self->takeId[1] = -1;
        self->takeId[0] = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[0].give) != 0) {
        self->give[0].give = 0;
        self->give[0].id = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[1].give) != 0) {
        self->give[1].give = 0;
        self->give[1].id = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[2].give) != 0) {
        self->give[2].give = 0;
        self->give[2].id = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[3].give) != 0) {
        self->give[3].give = 0;
        self->give[3].id = -1;
    }
    if (cDamageManage_ReleaseDamageGive(&D_00574380, self->give[4].give) != 0) {
        self->give[4].give = 0;
        self->give[4].id = -1;
    }
    if (self->om6EC != 0) {
        cOmBase_dieCommon(self->om6EC);
        self->om6EC = 0;
    }
    if (self->om6F0 != 0) {
        cOmBase_dieCommon(self->om6F0);
        self->om6F0 = 0;
    }
    if (self->om6F8 != 0) {
        cOmBase_dieCommon(self->om6F8);
        self->om6F8 = 0;
    }
    if (self->om6FC != 0) {
        cOmBase_dieCommon(self->om6FC);
        self->om6FC = 0;
    }
    if (self->om700 != 0) {
        cOmBase_dieCommon(self->om700);
        self->om700 = 0;
    }
    if (self->om704 != 0) {
        cOmBase_dieCommon(self->om704);
        self->om704 = 0;
    }
    if (self->om708 != 0) {
        cOmBase_dieCommon(self->om708);
        self->om708 = 0;
    }
    if (self->om734 != 0) {
        cOmBase_dieCommon(self->om734);
        self->om734 = 0;
    }
    if (self->om6F4 != 0) {
        cOmBase_dieCommon(self->om6F4);
        self->om6F4 = 0;
    }
    if (self->om70C != 0) {
        cOmBase_dieCommon(self->om70C);
        self->om70C = 0;
    }
    if (self->om730 != 0) {
        cOmBase_dieCommon(self->om730);
        self->om730 = 0;
    }
    if (self->om738 != 0) {
        cOmBase_dieCommon(self->om738);
        self->om738 = 0;
    }
    if (self->obj1964 != 0) {
        ReleaseObj(self->obj1964);
        self->obj1964 = 0;
    }
    if (self->obj1968 != 0) {
        ReleaseObj(self->obj1968);
        self->obj1968 = 0;
    }
    if (self->obj196C != 0) {
        ReleaseObj(self->obj196C);
        self->obj196C = 0;
    }
    if (self->obj1970 != 0) {
        ReleaseObj(self->obj1970);
        self->obj196C = 0;
    }
    if (self->obj1974 != 0) {
        ReleaseObj(self->obj1974);
        self->obj196C = 0;
    }
    if (self->obj196C != 0) {
        ReleaseObj(self->obj196C);
        self->obj196C = 0;
    }
    if (self->obj73C != 0) {
        ReleaseObj(self->obj73C);
        self->obj73C = 0;
    }
    if (self->obj740 != 0) {
        ReleaseObj(self->obj740);
        self->obj740 = 0;
    }
    if (self->obj744 != 0) {
        ReleaseObj(self->obj744);
        self->obj744 = 0;
    }
    if (self->obj748 != 0) {
        ReleaseObj(self->obj748);
        self->obj748 = 0;
    }
    if (self->obj74C != 0) {
        ReleaseObj(self->obj74C);
        self->obj74C = 0;
    }
    if (self->obj750 != 0) {
        ReleaseObj(self->obj750);
        self->obj750 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (self->arr754[i] != 0) {
            ReleaseObj(self->arr754[i]);
            self->arr754[i] = 0;
        }
    }
    cCollisionSolidManage_ReleaseUnit(&D_00462FC0, (struct cGameObj *)self);
}
