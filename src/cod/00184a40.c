/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl40.h"

extern void func_001852E8(void *arg0, unsigned int arg1);

/* Part 1: at 3/4, 1/2, 1/4 and none of its
 * hit points left, show break stage 1 to 4 (func_001852E8) and step stage;
 * at stage 4, mark the part dead. */
__attribute__((section(".text.func_00184A40")))
void func_00184A40(cOl40 *self) {
    float f1 = (float)self->partHp[1] / (float)self->partHpMax[1];
    switch (self->stage[1]) {
    case 0:
        if (f1 <= 0.75f) { func_001852E8(self, 1); self->stage[1] += 1; }
        break;
    case 1:
        if (f1 <= 0.5f) { func_001852E8(self, 2); self->stage[1] += 1; }
        break;
    case 2:
        if (f1 <= 0.25f) { func_001852E8(self, 3); self->stage[1] += 1; }
        break;
    case 3:
        if (f1 <= 0.0f) { func_001852E8(self, 4); self->stage[1] += 1; }
        break;
    case 4:
        self->dead[1] = 1;
        break;
    }
}
