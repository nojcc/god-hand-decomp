/* NON_MATCHING cEmSetParam_updateSetDataPos (sn-2.95.3-136): only the three float-to-int
 * conversions differ. Retail converts in place (cvt.w.s $f0, $f0; mfc1 $v0, $f0), where cc1
 * converts into a second register; the in-place form waits for fpu.h (decisions_needed.md, #15). */
#include "include_asm.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cRoomSave.h"

#ifdef NON_MATCHING
extern cRoomSaveEm *cRoomSave_findEm(cRoomSave *self, unsigned int id);

/* Stores pos (in 1/20 units) into the room-save record of enemy `no`, if it has one. */
__attribute__((section(".text.cEmSetParam_updateSetDataPos")))
void cEmSetParam_updateSetDataPos(cEmSetParam *self, unsigned int no, float *pos)
{
    cRoomSaveEm *em;

    /* cRoomSave *: cEmSetParam.h types the object cEmSetTable; it's the room save */
    em = cRoomSave_findEm((cRoomSave *)&D_005E8658, no);
    if (em != 0) {
        em->pos[0] = (int)(pos[0] * 20.0f);
        em->pos[1] = (int)(pos[1] * 20.0f);
        em->pos[2] = (int)(pos[2] * 20.0f);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", cEmSetParam_updateSetDataPos);
#endif
