/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObj.h"
#include "godhand/motion.h"

extern cSceAtManager D_005FEA60;
extern int FindNodeByHit_2C2490(cSceAtManager *mgr, void *shape, float *out);
extern int moveMotion(void *self);
extern float capVu0MagnitudeSqXZ(void *a0, void *a1);

/* cEm00.h does not name these yet: the point the enemy walks to, and a word cleared when the walk ends. */
#define EM_GOAL(self) ((float *)((char *)(self) + 0x6C0))
#define EM_1734(self) (*(int *)((char *)(self) + 0x1734))

/* Walk to the goal point: start the walk motion (or the turn-and-walk motion once the goal is in reach),
 * turn toward the goal while it is more than 0.5 away, and play the motion out. */
__attribute__((section(".text.func_00245538")))
void func_00245538(cEm00 *self)
{
    int nb;
    int mot;
    int sub;

    if (self->step == 0 && FindNodeByHit_2C2490(&D_005FEA60, self->pos, EM_GOAL(self)) == 1) {
        self->step = 2;
    }
    switch (self->step) {
    case 0:
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        default:
            mot = EM_RES_REC(EM_RES(self), 0x348);
            sub = EM_RES_REC(EM_RES(self), 0x34C);
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            mot = EM_RES_REC(EM_RES(self), 0xAE4);
            sub = EM_RES_REC(EM_RES(self), 0xAE8);
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            mot = EM_RES_REC(EM_RES(self), 0x13D8);
            sub = EM_RES_REC(EM_RES(self), 0x13DC);
            break;
        }
        func_002A8578(self, mot, sub, 3, 0.0f, nb, 0);
        self->step++;
    case 1:
        if (moveMotion(self) != 0) {
            EM_1734(self) = 0;
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        nb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        default:
            mot = EM_RES_REC(EM_RES(self), 0x350);
            sub = EM_RES_REC(EM_RES(self), 0x354);
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218:
        case 0x245: case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            mot = EM_RES_REC(EM_RES(self), 0xAEC);
            sub = EM_RES_REC(EM_RES(self), 0xAF0);
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225:
        case 0x22C: case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249:
        case 0x24C: case 0x24D: case 0x24E: case 0x252: case 0x25A:
            mot = EM_RES_REC(EM_RES(self), 0x13E0);
            sub = EM_RES_REC(EM_RES(self), 0x13E4);
            break;
        }
        func_002A8578(self, mot, sub, 3, 0.0f, nb, 0);
        self->timerA = 1;
        self->step++;
    case 3:
        if (capVu0MagnitudeSqXZ(EM_GOAL(self), self->pos) > 0.25f && self->timerA != 0) {
            cGameObj_SetTgtTurn((cGameObj *)self, (const cVec *)EM_GOAL(self), self->speedRate * 0.3926991f);
        } else {
            self->timerA = 0;
        }
        if (moveMotion(self) != 0) {
            self->step = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
}
