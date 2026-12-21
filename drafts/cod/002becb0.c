/* NON_MATCHING func_002BECB0 (sn-2.95.3-136): same instructions and both slot pointers as retail;
 * retail fills the empty-key test's delay slot with the index shift (bnez, 0x2BECCC), this C annuls
 * it and fills it with the increment (bnel). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cRoomSave.h"

__attribute__((section(".text.func_002BECB0")))
void func_002BECB0(cRoomSave *self, long key)
{
    cRoomSaveSlot *t;
    cRoomSaveSlot *p;
    unsigned int i;

    if (key == 0)
        return;
    t = self->data->slot;
    for (i = 0, p = t; i < ROOMSAVE_SLOT_NUM; i++, p++) {
        if (p->key == 0) {
            t[i].key = key;
            self->data->slot[i].used = 1;
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002BECB0);
#endif
