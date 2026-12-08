/* NON_MATCHING func_001F32A0 (sn-2.95.3-136): colours are COLs (CustomIDWork.h) passed by
 * value in one register. Register choice differs: retail builds col from an uninitialised a3
 * into a2 (from/to in t0/a2); ours uses a1 and t0/a3. */
#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"
#include "godhand/CustomIDPanel.h"
#include "include_asm.h"

#ifdef NON_MATCHING

typedef struct CustomIDPanelAnim {
    int state;
    int timer;
} CustomIDPanelAnim;

typedef struct CustomIDPanel {
    int flags;
    char unk004[0xC];
    cIDBaseObj id;
    char unk058[0x60 - 0x58];
    CustomIDWork work[0x12];
    CustomIDPanelAnim anim[3];
    cIDBaseObj id2;
    char unk978[0x980 - 0x978];
    CustomIDWork sub[3];
} CustomIDPanel;

void func_001F32A0(CustomIDPanel *self)
{
    long flags;
    COL col, from, to;

    flags = self->flags;
    if (((flags >> 2) & 1) == 0) {
        return;
    }
    switch (self->anim[2].state) {
    case 0:
        col.r = 0x80; col.g = 0x80; col.b = 0x80; col.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8(&self->work[4], COL_FROM_WORD(0), col, 0xF);
        SetCustomIDDispOneOrAll_1F29C0(self, 4, 1);
        self->anim[2].timer = 15;
        self->anim[2].state++;
        break;
    case 1:
        if (self->anim[2].timer == 0) {
            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0x80; to.g = 0x80; to.b = 0x80; to.a = 0x4D;
            CustomIDWork_SetColorAnimSin(&self->work[4], from, to, 5);
            self->anim[2].state++;
        } else {
            self->anim[2].timer--;
        }
        break;
    case 2:
        break;
    }
}

#else

INCLUDE_ASM("asm/nonmatching", func_001F32A0);

#endif
