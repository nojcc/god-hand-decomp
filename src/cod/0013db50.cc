/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/CustomIDPanel.h"
#include "godhand/IDPanelScreen.h"

/* Icon screen intro, one step per call: 0 sets an 8-frame wait; 1 after it flashes panel 4
 * white; 2 shows panels 0 and 2 and squashes panel 2's width to 0 over 20 frames; 3 after it
 * fades panel 4 out and fades panel 1 in; 4 after that pulses panel 1; 5 waits for the screen
 * to reach step 2; 6 fades panel 3 in; 7 is done. Each wait counts flashTimer down. */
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
            COL col;

            col.r = 0x80; col.g = 0x80; col.b = 0x80; col.a = 0x80;
            CustomIDWork_SetColorAnimNormal_2D6898(&self->cw[4], col, 1);
            /* CustomIDPanel.h declares SetDisp on char * */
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
        func_002D69A8(&self->cw[2], 1.0f, 0.0f, self->flashTimer);
        self->flashStep++;
        break;
    case 3:
        if (self->flashTimer == 0) {
            COL from, to, off, on;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0;
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[4], from, to, 0xF);
            CustomIDWork_SetDisp((char *)&self->cw[1], 1);
            off.r = 0; off.g = 0; off.b = 0; off.a = 0;
            on.r = 0x80; on.g = 0x80; on.b = 0x80; on.a = 0x80;
            CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[1], off, on, 6);
            self->flashTimer = 6;
            self->flashStep++;
        } else {
            self->flashTimer--;
        }
        break;
    case 4:
        if (self->flashTimer == 0) {
            COL from, to;

            from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0x80;
            to.r = 0xD0; to.g = 0xD0; to.b = 0xD0; to.a = 0x80;
            CustomIDWork_SetColorAnimSin(&self->cw[1], from, to, 6);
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
        COL from, to;

        CustomIDWork_SetDisp((char *)&self->cw[3], 1);
        from.r = 0x80; from.g = 0x80; from.b = 0x80; from.a = 0;
        to.r = 0x80; to.g = 0x80; to.b = 0x80; to.a = 0x80;
        CustomIDWork_SetColorAnimNormal_2D68D8(&self->cw[3], from, to, 0x1E);
        self->flashStep++;
        break;
    }
    case 7:
        break;
    }
}

}
