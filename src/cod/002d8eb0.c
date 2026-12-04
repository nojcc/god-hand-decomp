/* sn-2.95.3-136 matched TU. */
#include "godhand/cWorldLight.h"

/* Look up the active preset slot entry for self->areaId, using the cached
 * areaIdx when areaId matches areaIdPrev, or scanning areaTbl and the slot's
 * entries otherwise. */
__attribute__((section(".text.func_002D8EB0")))
int *func_002D8EB0(cWorldLight *self)
{
    int idx;
    unsigned int i;
    unsigned int j;

    idx = self->unk16288;
    if (self->flags & WORLDLIGHT_FLAG_FADING) {
        idx = self->fadeSlot;
    }
    if (self->slot[idx] == 0) {
        return 0;
    }
    if (self->areaTbl == 0) {
        return 0;
    }
    if (self->slot[idx]->num == 0) {
        return 0;
    }
    if (self->areaId == 0) {
        self->areaIdPrev = 0;
        return 0;
    }
    if (self->areaIdPrev == self->areaId) {
        return self->slot[idx]->ent[self->areaIdx].data;
    }
    self->areaIdPrev = self->areaId;
    for (i = 0; i < self->areaTbl->num; i++) {
        if (self->areaId == self->areaTbl->ent[i].id) {
            for (j = 0; j < self->slot[idx]->num; j++) {
                if (self->areaTbl->ent[i].id == self->slot[idx]->ent[j].id) {
                    self->areaIdx = j;
                    return self->slot[idx]->ent[j].data;
                }
            }
        }
    }
    return 0;
}
