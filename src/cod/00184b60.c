/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl40.h"

extern void cOmBase_setDispModeLayers1E(void *a0, int a1);
extern void func_00185690(void *a0, int a1);

/* Part 2: at 95% and 90% of its hit points switch the display layers
 * (modes 1 and 4), at 3/4, 1/2, 1/4 and none show break stage 1 to 4
 * (func_00185690), stepping stage each time; at stage 6, mark it dead. */
__attribute__((section(".text.func_00184B60")))
void func_00184B60(cOl40 *self) {
    float f1 = (float)self->partHp[2] / (float)self->partHpMax[2];
    switch (self->stage[2]) {
    case 0:
        if (f1 <= 0.95f) { cOmBase_setDispModeLayers1E(self, 1); self->stage[2] += 1; }
        break;
    case 1:
        if (f1 <= 0.9f) { cOmBase_setDispModeLayers1E(self, 4); self->stage[2] += 1; }
        break;
    case 2:
        if (f1 <= 0.75f) { func_00185690(self, 1); self->stage[2] += 1; }
        break;
    case 3:
        if (f1 <= 0.5f) { func_00185690(self, 2); self->stage[2] += 1; }
        break;
    case 4:
        if (f1 <= 0.25f) { func_00185690(self, 3); self->stage[2] += 1; }
        break;
    case 5:
        if (f1 <= 0.0f) { func_00185690(self, 4); self->stage[2] += 1; }
        break;
    case 6:
        self->dead[2] = 1;
        break;
    }
}
