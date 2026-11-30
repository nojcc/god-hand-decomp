/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageUnitFn.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cOmBase.h"
#include "godhand/motion.h"

typedef struct cOm1AB168Table {
    int v[6];
} cOm1AB168Table;

typedef struct cOm1AB168Vol {
    char unk00[0x8];
    int flags;                          /* 0x08 */
} cOm1AB168Vol;

typedef struct cOm1AB168 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    cDamageUnit *unk604;                /* 0x604 */
    cDamageUnit *give;                  /* 0x608 */
    cOm1AB168Vol *vol[3];               /* 0x60C */
    char unk618[0x61C - 0x618];
    int giveCollId;                     /* 0x61C */
    char unk620[0x9A0 - 0x620];
    void *unk9A0;                       /* 0x9A0 */
    char unk9A4[0x9D0 - 0x9A4];
    int unk9D0;                         /* 0x9D0 */
    int unk9D4;                         /* 0x9D4 */
    int unk9D8;                         /* 0x9D8 */
    int unk9DC;                         /* 0x9DC */
    char unk9E0[0x9E8 - 0x9E0];
    int unk9E8;                         /* 0x9E8 */
} cOm1AB168;

extern cOm1AB168Table D_00427C90;
extern cOm1AB168Table D_00427CA8;

extern int Level_rollChance(int unused, int level);
extern int cOmBase_rollChance(void *self, int level);
extern int func_001AE700(void *a0);

#define PACK_OFF(p, off) (*(int *)((char *)(p) + (off)) + (int)(p))

/* Step the five-phase attack state machine (0..4), selecting motion/sequence
 * slots from the resource pack and scaling timers by game level. */
__attribute__((section(".text.func_001AB168")))
void func_001AB168(cOm1AB168 *self)
{
    int mot0[3] = {
        PACK_OFF(self->base.pack, 0x10),
        PACK_OFF(self->base.pack, 0x1C),
        PACK_OFF(self->base.pack, 0x28),
    };
    int mot1[3] = {
        PACK_OFF(self->base.pack, 0x14),
        PACK_OFF(self->base.pack, 0x20),
        PACK_OFF(self->base.pack, 0x2C),
    };
    int mot2[3] = {
        PACK_OFF(self->base.pack, 0x18),
        PACK_OFF(self->base.pack, 0x24),
        PACK_OFF(self->base.pack, 0x30),
    };
    int seq0[3] = {
        PACK_OFF(self->base.pack, 0x44),
        PACK_OFF(self->base.pack, 0x48),
        PACK_OFF(self->base.pack, 0x4C),
    };
    int seq1[3] = {
        PACK_OFF(self->base.pack, 0x5C),
        PACK_OFF(self->base.pack, 0x60),
        PACK_OFF(self->base.pack, 0x64),
    };
    int seq2[3] = {
        PACK_OFF(self->base.pack, 0x50),
        PACK_OFF(self->base.pack, 0x54),
        PACK_OFF(self->base.pack, 0x58),
    };
    int lvl = cCoreSave_getGameLevel(&D_00569B70);
    cOm1AB168Table tbl1 = D_00427C90;
    cOm1AB168Table tbl2 = D_00427CA8;

    if (lvl > 5) {
        lvl = 5;
    }

    switch (self->base.step) {
    case 0:
        self->unk9D0 &= ~0x20000000;
        self->unk9DC = tbl2.v[lvl];
        func_002A8578(self, mot0[self->base.stepArg], seq0[self->base.stepArg], 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 1:
        self->unk9DC--;
        if (self->unk9DC < 0) {
            self->unk9DC = 0;
            self->unk9D0 |= 0x40000000;
        }
        if ((self->base.seqFlags & 1) && self->give != 0) {
            self->give->power = 40;
            cDamageUnit_SetDamageCollFlashActiveById(self->give, self->giveCollId, 1, 1);
        }
        if (moveMotion(self) != 0) {
            if (Level_rollChance((int)self, lvl) != 0) {
                self->base.step = 2;
                self->unk9D8 = tbl1.v[lvl];
            } else if (cOmBase_rollChance(self, lvl) != 0) {
                if (self->unk9A0 != 0) {
                    self->base.stepArg = func_001AE700(self->unk9A0);
                }
                self->unk9D0 = (self->unk9D0 | 0x20000000) & ~0x40000000;
                self->unk9DC = tbl2.v[lvl];
                func_002A8578(self, mot0[self->base.stepArg], seq0[self->base.stepArg], 10, 0.0f, 0, 0);
            } else {
                cDamageUnit_SetDamageCollActive(self->unk604, 1);
                self->vol[self->base.stepArg]->flags |= 1;
                func_002A8578(self, mot2[self->base.stepArg], seq2[self->base.stepArg], 10, 0.0f, 0, 0);
                self->base.step = 4;
            }
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        break;

    case 2:
        cDamageUnit_SetDamageCollActive(self->unk604, 1);
        self->vol[self->base.stepArg]->flags |= 1;
        func_002A8578(self, mot1[self->base.stepArg], seq1[self->base.stepArg], 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 3:
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        self->unk9D8--;
        if (self->unk9D8 < 0) {
            self->unk9D8 = 0;
            func_002A8578(self, mot2[self->base.stepArg], seq2[self->base.stepArg], 10, 0.0f, 0, 0);
            self->base.step++;
        }
        break;

    case 4:
        if (self->unk9E8++ >= 61) {
            cDamageUnit_SetDamageCollActive(self->unk604, 0);
            self->vol[self->base.stepArg]->flags &= ~1;
        }
        if (moveMotion(self) != 0) {
            self->unk9E8 = 0;
            cDamageUnit_SetDamageCollActive(self->unk604, 0);
            self->vol[self->base.stepArg]->flags &= ~1;
            self->unk9D4 = 60;
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}
