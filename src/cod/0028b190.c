/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmWeapon.h"

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmLinked.h"
#include "godhand/cloth.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/motion.h"
#include "godhand/player.h"

/* Declared in work's headers, not in main's. */
extern void func_00283BE8(cEmLinked *self, cGameObj *parent, int idx);
extern void cEm53_SetParent(cEmLinked *self, cGameObj *parent, int idx);
extern void cEm57_SetParent(cEmLinked *self, cGameObj *parent, int idx);

/* The base enemy keeps other records than the ones cEm00.h names for the
 * derived enemies at these offsets: KageInit's two 0x750-byte shadow work
 * areas from 0x670 to 0x1510 (over damageTake to unk904), its room entry
 * copy at 0x1510, fourteen mesh nodes from 0x1550 (over unk155C to
 * watchArg), five weapon objects from 0x1638 (over flags1644) and four child
 * objects from 0x164C (over unk1650). */
static __inline__ void cModelNode_hide(cModelNode *node)
{
    if (node != 0)
        node->dispFlags |= 1;
}

static __inline__ void SET_EM_DATA_copy(SET_EM_DATA *dst, const SET_EM_DATA *src)
{
    dst->objId = src->objId;
    cVec_copy3(&dst->pos, &src->pos);
    dst->rot = src->rot;
    dst->flags = src->flags;
    dst->seBank = src->seBank;
    dst->seNo = src->seNo;
    dst->appPattern = src->appPattern;
    dst->entryNo = src->entryNo;
}

#define CEM00_SET(self)     ((SET_EM_DATA *)((char *)(self) + 0x1510))
#define CEM00_SHADOW(self)  ((char *)(self) + 0x670)
#define CEM00_MESH(self)    ((cModelNode **)((char *)(self) + 0x1550))
#define CEM00_WEAPON(self)  ((cOmWeapon **)((char *)(self) + 0x1638))
#define CEM00_CHILD(self)   ((cGameObj **)((char *)(self) + 0x164C))

extern unsigned char D_00747A50[];
extern char D_003C3F68[];
extern char D_00448F38[];
extern char D_00448F40[];
extern char D_00448F48[];
extern char D_00448F50[];
extern char D_00448F58[];
extern char D_00448F60[];
extern char D_00448F68[];
extern char D_00448F70[];
extern char D_00448F78[];
extern char D_00448F80[];
extern char D_00448F90[];
extern char D_00448F98[];
extern char D_00448FA0[];
extern char D_00448FA8[];
extern char D_00448FB8[];
extern char D_00448FC0[];
extern char D_00448FC8[];
extern char D_00448FD8[];
extern char D_00448FE8[];
extern char D_00448FF0[];
extern char D_00448FF8[];
extern char D_00449000[];
extern char D_00449008[];

/* Sets up an enemy from its room entry: copies the entry, loads the model,
 * sets the model scale for the enemy number, starts the appearance's
 * motion, looks up and hides the meshes, creates the weapons and the child
 * objects some enemies carry. Returns 0 if the model can't be loaded. */
__attribute__((section(".text.func_0028B190")))
int func_0028B190(cEm00 *self, SET_EM_DATA *data, int arg)
{
    SET_EM_DATA_copy(CEM00_SET(self), data);
    self->emNo = data->seBank;
    if (func_0028C400(self) == 0) {
        return 0;
    }
    func_0028EBF0(self, data, arg);
    self->unk531 = 0;
    func_0028CED8(self);
    func_0028CDD0(self);
    self->scale.x = self->scale.y = self->scale.z = 1.04f;
    switch (self->emNo) {
    case 0x220: case 0x221: case 0x222:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x223:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x250: case 0x251:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x260:
        self->scale.x = self->scale.y = self->scale.z = 2.0f;
        break;
    case 0x264:
        self->scale.x = self->scale.y = self->scale.z = 1.5f;
        break;
    case 0x265:
        self->scale.x = self->scale.y = self->scale.z = 1.5f;
        break;
    case 0x26A:
        self->scale.x = self->scale.y = self->scale.z = 20.0f;
        break;
    case 0x23B:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x205: case 0x206: case 0x207: case 0x209: case 0x20A: case 0x20C:
    case 0x20D: case 0x20F: case 0x211: case 0x21F: case 0x224: case 0x245:
    case 0x270: case 0x271: case 0x272: case 0x273: case 0x274:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x247:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x241:
        self->scale.x = self->scale.y = self->scale.z = 1.08f;
        break;
    case 0x210: case 0x226:
        self->scale.x = self->scale.y = self->scale.z = 1.25f;
        break;
    case 0x21C:
        self->scale.x = self->scale.y = self->scale.z = 1.02f;
        if (D_00747A50[1] == 8) {
            self->scale.x = self->scale.y = self->scale.z = 1.15f;
        }
        break;
    case 0x208: case 0x20B:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x275: case 0x276:
        self->scale.x = self->scale.y = self->scale.z = 1.3f;
        break;
    case 0x204: case 0x227: case 0x228: case 0x229: case 0x22A: case 0x22B:
    case 0x23A: case 0x243: case 0x244: case 0x24B:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x22C: case 0x22D: case 0x22E: case 0x22F:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x24A:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x249: case 0x24E:
        self->scale.x = self->scale.y = self->scale.z = 1.15f;
        break;
    case 0x225: case 0x24D:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x278: case 0x279:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x20E:
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        break;
    case 0x218: case 0x246:
        self->scale.x = self->scale.y = self->scale.z = 1.2f;
        break;
    case 0x256:
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        /* fallthrough: retail stores the same scale again */
    case 0x213: case 0x214: case 0x215: case 0x217: case 0x24F: case 0x252:
        self->scale.x = self->scale.y = self->scale.z = 1.1f;
        break;
    }
    switch (CEM00_SET(self)->appPattern) {
    case 0:
    default:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x80), 0, 0, 0.0f, 0, 0);
        break;
    case 1:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x84), 0, 0, 0.0f, 0, 0);
        break;
    case 2:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x88), 0, 0, 0.0f, 0, 0);
        break;
    case 3:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x8C), 0, 0, 0.0f, 0, 0);
        break;
    case 4:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x90), 0, 0, 0.0f, 0, 0);
        break;
    case 5:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x94), 0, 0, 0.0f, 0, 0);
        break;
    case 6:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x98), 0, 0, 0.0f, 0, 0);
        break;
    case 7:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x9C), 0, 0, 0.0f, 0, 0);
        break;
    case 8:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xA0), 0, 0, 0.0f, 0, 0);
        break;
    case 9:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xA4), 0, 0, 0.0f, 0, 0);
        break;
    case 10:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xA8), 0, 0, 0.0f, 0, 0);
        break;
    case 11:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xAC), 0, 0, 0.0f, 0, 0);
        break;
    case 12:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xB0), 0, 0, 0.0f, 0, 0);
        break;
    case 13:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xB4), 0, 0, 0.0f, 0, 0);
        break;
    case 14:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xB8), 0, 0, 0.0f, 0, 0);
        break;
    case 15:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xBC), 0, 0, 0.0f, 0, 0);
        break;
    case 16:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xC0), 0, 0, 0.0f, 0, 0);
        break;
    case 17:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xC4), 0, 0, 0.0f, 0, 0);
        break;
    case 18:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xC8), 0, 0, 0.0f, 0, 0);
        break;
    case 19:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xCC), 0, 0, 0.0f, 0, 0);
        break;
    case 20:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xD0), 0, 0, 0.0f, 0, 0);
        break;
    case 21:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xD4), 0, 0, 0.0f, 0, 0);
        break;
    case 22:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xD8), 0, 0, 0.0f, 0, 0);
        break;
    case 23:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xDC), 0, 0, 0.0f, 0, 0);
        break;
    case 24:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xE0), 0, 0, 0.0f, 0, 0);
        break;
    case 25:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xE4), 0, 0, 0.0f, 0, 0);
        break;
    case 26:
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0xE8), 0, 0, 0.0f, 0, 0);
        break;
    }
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->ik, self);
    cModel_calcWorldParts((cModel *)self);
    cParts_setRotationOrder((char *)self, 4);
    cObjBase_KageInit((struct cObjBase *)self, CEM00_SHADOW(self), D_003C3F68);

    CEM00_MESH(self)[0] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F38);
    CEM00_MESH(self)[1] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F40);
    CEM00_MESH(self)[2] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F48);
    CEM00_MESH(self)[3] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F50);
    CEM00_MESH(self)[4] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F58);
    CEM00_MESH(self)[5] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F60);
    CEM00_MESH(self)[6] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F68);
    CEM00_MESH(self)[7] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F70);
    cModelNode_hide(CEM00_MESH(self)[0]);
    cModelNode_hide(CEM00_MESH(self)[2]);
    cModelNode_hide(CEM00_MESH(self)[3]);
    cModelNode_hide(CEM00_MESH(self)[4]);
    cModelNode_hide(CEM00_MESH(self)[6]);
    cModelNode_hide(CEM00_MESH(self)[7]);
    CEM00_MESH(self)[8] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F78);
    CEM00_MESH(self)[9] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F80);
    CEM00_MESH(self)[10] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F90);
    cModelNode_hide(CEM00_MESH(self)[10]);
    CEM00_MESH(self)[12] = cModel_getMeshPtr_14B730((cModel *)self, D_00448F98);
    switch (self->emNo) {
    case 0x22B:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FA0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FA8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FB8));
        break;
    case 0x204:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FB8));
        break;
    case 0x24A:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FC0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FC8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FD8));
        break;
    case 0x240:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FD8));
        break;
    case 0x201: case 0x228:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FE8));
        break;
    case 0x242:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF0));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF8));
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00449000));
        break;
    case 0x243: case 0x244:
        cModelNode_hide(cModel_getMeshPtr_14B730((cModel *)self, D_00448FF0));
        break;
    case 0x256:
        /* retail's table runs to this enemy, which hides no meshes */
        break;
    }
    CEM00_MESH(self)[13] = cModel_getMeshPtr_14B730((cModel *)self, D_00449008);
    cModelNode_hide(CEM00_MESH(self)[13]);

    CEM00_WEAPON(self)[0] = 0;
    CEM00_WEAPON(self)[1] = 0;
    CEM00_WEAPON(self)[2] = 0;
    CEM00_WEAPON(self)[3] = 0;
    switch (self->emNo) {
    case 0x205: case 0x207: case 0x224:
        CEM00_WEAPON(self)[0] = func_0028D048(self, 0x365);
        cOmBase_attachWeaponGrip((cOmBase *)self, CEM00_WEAPON(self)[0], 0);
        CEM00_WEAPON(self)[1] = func_0028D048(self, 0x365);
        cOmBase_attachWeaponGrip((cOmBase *)self, CEM00_WEAPON(self)[1], 1);
        break;
    case 0x225: case 0x24D:
        CEM00_WEAPON(self)[0] = func_0028D048(self, 0x37D);
        cOmBase_attachWeaponGrip((cOmBase *)self, CEM00_WEAPON(self)[0], 0);
        CEM00_WEAPON(self)[1] = func_0028D048(self, 0x37D);
        cOmBase_attachWeaponGrip((cOmBase *)self, CEM00_WEAPON(self)[1], 1);
        break;
    case 0x208:
        CEM00_WEAPON(self)[2] = func_0028D048(self, 0x367);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[2], 0);
        break;
    case 0x21E:
        CEM00_WEAPON(self)[2] = func_0028D048(self, 0x36C);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[2], 2);
        break;
    case 0x22F:
        CEM00_WEAPON(self)[2] = func_0028D048(self, 0x370);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[2], 2);
        break;
    case 0x217:
        CEM00_WEAPON(self)[3] = func_0028D048(self, 0x36F);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[3], 5);
        if (CEM00_WEAPON(self)[3] != 0) {
            Obj1D00_ClearState_7((cOmBase *)CEM00_WEAPON(self)[3]);
        }
        break;
    case 0x213:
        CEM00_WEAPON(self)[3] = func_0028D048(self, 0x37A);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[3], 5);
        if (CEM00_WEAPON(self)[3] != 0) {
            Obj1D00_ClearState_7((cOmBase *)CEM00_WEAPON(self)[3]);
        }
        break;
    }
    if (CEM00_SET(self)->flags & 0x100) {
        CEM00_WEAPON(self)[2] = func_0028D048(self, 0x37F);
        cOmWeapon_loadEffectParamsByType((cOmBase *)self, CEM00_WEAPON(self)[2], 10);
    }
    CEM00_WEAPON(self)[4] = 0;
    if (CEM00_SET(self)->flags & 0x200) {
        func_0028D138(self, (struct cOmWeapon *)func_0028D048(self, 0x369), 0x369);
    }

    CEM00_CHILD(self)[3] = 0;
    if (self->emNo == 0x2FF) {
        CEM00_CHILD(self)[3] = CreateObj(0x101, 0xFFFF);
        if (CEM00_CHILD(self)[3] != 0) {
            if (cGameObj_vt(CEM00_CHILD(self)[3])->initial((char *)CEM00_CHILD(self)[3] + cGameObj_vt(CEM00_CHILD(self)[3])->initialDelta)) {
                pl01__SetParent((pl01 *)CEM00_CHILD(self)[3], (cGameObj *)self, 0x11);
                CEM00_CHILD(self)[3]->actorGroup &= 0x7FFFFFFF;
                CEM00_CHILD(self)[3]->actorGroup |= 0x40000000;
            } else {
                CEM00_CHILD(self)[3] = 0;
            }
        }
    }
    CEM00_CHILD(self)[0] = 0;
    if (self->emNo == 0x279) {
        CEM00_CHILD(self)[0] = CreateObj(0x27A, 0xFFFF);
        if (CEM00_CHILD(self)[0] != 0) {
            if (cGameObj_vt(CEM00_CHILD(self)[0])->initial((char *)CEM00_CHILD(self)[0] + cGameObj_vt(CEM00_CHILD(self)[0])->initialDelta)) {
                func_00283BE8((cEmLinked *)CEM00_CHILD(self)[0], (cGameObj *)self, 2);
            } else {
                CEM00_CHILD(self)[0] = 0;
            }
        }
    }
    CEM00_CHILD(self)[1] = 0;
    if (self->emNo == 0x252) {
        CEM00_CHILD(self)[1] = CreateObj(0x253, 0xFFFF);
        if (CEM00_CHILD(self)[1] != 0) {
            if (cGameObj_vt(CEM00_CHILD(self)[1])->initial((char *)CEM00_CHILD(self)[1] + cGameObj_vt(CEM00_CHILD(self)[1])->initialDelta)) {
                cEm53_SetParent((cEmLinked *)CEM00_CHILD(self)[1], (cGameObj *)self, 2);
            } else {
                CEM00_CHILD(self)[1] = 0;
            }
        }
    }
    CEM00_CHILD(self)[2] = 0;
    if (self->emNo == 0x256) {
        if (self->actorId == 0x258) {
            CEM00_CHILD(self)[2] = CreateObj(0x259, 0xFFFF);
        } else {
            CEM00_CHILD(self)[2] = CreateObj(0x257, 0xFFFF);
        }
        if (CEM00_CHILD(self)[2] != 0) {
            if (cGameObj_vt(CEM00_CHILD(self)[2])->initial((char *)CEM00_CHILD(self)[2] + cGameObj_vt(CEM00_CHILD(self)[2])->initialDelta)) {
                cEm57_SetParent((cEmLinked *)CEM00_CHILD(self)[2], (cGameObj *)self, 0x11);
            } else {
                CEM00_CHILD(self)[2] = 0;
            }
        }
    }
    return 1;
}
