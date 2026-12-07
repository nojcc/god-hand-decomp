/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDPanel.h"
#include "godhand/CustomIDWork.h"
#include "godhand/IDPanelScreen.h"

/* Kept local: MIPS EABI passes floats in $f12/$f13 and unsigned short in $a1;
 * frames last matches retail's delay-slot lhu $a1 (frames second: 4 words off at 0xec..0x100). */
extern void func_002D69A8(void *work, float from, float to, unsigned short frames);
extern void CustomIDWork_SetColorAnimNormal_2D68D8(void *work, unsigned int from, unsigned int to,
                                                   int frames);

/* Icon screen intro: flash panel 4 white, show panels 0 and 2 and grow panel 2,
 * fade panel 4 and bring in panel 1, pulse panel 1, wait for child screens, then fade in panel 3.
 */
__attribute__((section(".text.func_0013DB50")))
void func_0013DB50(IDPanelScreen *self)
{
    switch (self->flashStep) {
    case 0:
        self->flashTimer = 8;
        self->flashStep++;
        break;
    case 1:
        if (self->flashTimer == 0) {
            CustomIDColor col;

            col.r = 0x80; col.g = 0x80; col.b = 0x80; col.a = 0x80;
            CustomIDWork_SetColorAnimNormal_2D6898((char *)&self->cw[4], *(unsigned int *)&col, 1);
            CustomIDWork_SetDisp((char *)&self->cw[4], 1);
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 2:
        self->flashTimer = 0x14;
        CustomIDWork_SetDisp((char *)&self->cw[0], 1);
        CustomIDWork_SetDisp((char *)&self->cw[2], 1);
        func_002D69A8((char *)&self->cw[2], 1.0f, 0.0f, self->flashTimer);
        self->flashStep++;
        break;
    case 3:
        if (self->flashTimer == 0) {
            CustomIDColor from, to, off, on;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0;
            CustomIDWork_SetColorAnimNormal_2D68D8((char *)&self->cw[4], *(unsigned int *)&from,
                                                   *(unsigned int *)&to, 0xF);
            CustomIDWork_SetDisp((char *)&self->cw[1], 1);
            /* Zero colour built in CustomIDColor like from/to/on; literal 0 keeps on in $fp (206 vs
             * 207 words). */
            off.r = 0; off.g = 0; off.b = 0; off.a = 0;
            on.r = 0x80; on.g = 0x80; on.b = 0x80; on.a = 0x80;
            CustomIDWork_SetColorAnimNormal_2D68D8((char *)&self->cw[1], *(unsigned int *)&off,
                                                   *(unsigned int *)&on, 6);
            self->flashTimer = 6;
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 4:
        if (self->flashTimer == 0) {
            CustomIDColor from, to;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0x80;
            CustomIDWork_SetColorAnimSin((char *)&self->cw[1], *(unsigned int *)&from,
                                         *(unsigned int *)&to, 6);
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 5:
        if (self->step == 2) {
            self->flashStep++;
        }
        break;
    case 6: {
        CustomIDColor from, to;

        CustomIDWork_SetDisp((char *)&self->cw[3], 1);
        from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0;
        to.r = 0x80; to.g = 0x80; to.b = 0x80; to.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8((char *)&self->cw[3], *(unsigned int *)&from,
                                               *(unsigned int *)&to, 0x1E);
        self->flashStep++;
        break;
    }
    case 7:
        break;
    }
}
