/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/CustomIDWork.h"

extern void CustomIDWork_SetOffsetPosX(void *a0, int a1);
extern void CustomIDWork_SetMoveOffsetPosX(void *a0, int a1, int a2, int a3);
extern void SetFlagOnEntries7C_1D51B8(void *a0, int a1, int a2);

/* sn-2.95.3-136 matched TU. */






__attribute__((section(".text.func_001D6460")))
void func_001D6460(void *a0, int a1, int a2, int a3) {
    char *s0 = (char *)a0;
    switch (a1 & 0xFFFF) {
    default:
    case 0:
        CustomIDWork_SetOffsetPosX(s0 + 0xA8C, -0x1C2);
        SetFlagOnEntries7C_1D51B8(s0, 0x15, 0);
        break;
    case 1:
        CustomIDWork_SetOffsetPosX(s0 + 0xA8C, 0);
        SetFlagOnEntries7C_1D51B8(s0, 0x15, 1);
        break;
    case 2:
        CustomIDWork_SetMoveOffsetPosX(s0 + 0xA8C, -0x1C2, 0, 0x14);
        SetFlagOnEntries7C_1D51B8(s0, 0x15, 1);
        break;
    case 3:
        CustomIDWork_SetMoveOffsetPosX(s0 + 0xA8C, 0, 0x1C2, 0x14);
        SetFlagOnEntries7C_1D51B8(s0, 0x15, 1);
        break;
    case 4: {
        /* the owner has no record type yet; its CustomIDWork sits at 0xA8C */
        CustomIDWork *p = (CustomIDWork *)(s0 + 0xA8C);
        COL from, to;
        from.b = 0x80;
        from.g = 0x80;
        from.r = 0x80;
        from.a = 0;
        to.b = 0x80;
        to.g = 0x80;
        to.r = 0x80;
        to.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8(p, from, to, 8);
        CustomIDWork_SetOffsetPosX(p, 0);
        SetFlagOnEntries7C_1D51B8(s0, 0x15, 1);
        break;
    }
    }
}

}
