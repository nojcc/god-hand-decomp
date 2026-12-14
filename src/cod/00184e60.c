/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl40.h"

extern void SetMeshLayerAndPlayEffect(void *a0, int a1);
extern void func_00185CB8(void *a0, int a1);

/* Part 4: at 95% and 90% of its hit points SetMeshLayerAndPlayEffect (1, 4),
 * at 3/4, 1/2, 1/4 and none func_00185CB8 (1 to 4), stepping stage each
 * time; at stage 6, mark it dead. */
__attribute__((section(".text.func_00184E60")))
void func_00184E60(cOl40 *self) {
    float f1 = (float)self->partHp[4] / (float)self->partHpMax[4];
    switch (self->stage[4]) {
    case 0:
        if (f1 <= 0.95f) { SetMeshLayerAndPlayEffect(self, 1); self->stage[4] += 1; }
        break;
    case 1:
        if (f1 <= 0.9f) { SetMeshLayerAndPlayEffect(self, 4); self->stage[4] += 1; }
        break;
    case 2:
        if (f1 <= 0.75f) { func_00185CB8(self, 1); self->stage[4] += 1; }
        break;
    case 3:
        if (f1 <= 0.5f) { func_00185CB8(self, 2); self->stage[4] += 1; }
        break;
    case 4:
        if (f1 <= 0.25f) { func_00185CB8(self, 3); self->stage[4] += 1; }
        break;
    case 5:
        if (f1 <= 0.0f) { func_00185CB8(self, 4); self->stage[4] += 1; }
        break;
    case 6:
        self->dead[4] = 1;
        break;
    }
}
