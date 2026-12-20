/* SN ProDG ee-gcc 2.95.3 matched TU. */

#include "godhand/CustomIDWork.h"
#include "godhand/ColiseumEmDisp.h"
#include "godhand/Poker.h"

extern void CustomIDWork_SetDisp(CustomIDWork *self, int show);
extern struct T32 D_0042B5B0;
extern int CustomIDWork_SetNumber(int a0, int a1);

/* Show (disp nonzero) or hide element id of the poker table's display, or all of them when id is
 * POKER_ELEM_NUM (0x1DD278, 0x1DD2D8). Element 0 is always skipped (0x1DD288, 0x1DD2B0,
 * 0x1DD2E8, 0x1DD310). */
__attribute__((section(".text.SetCustomIDDispOneOrAll_1DD258")))
void SetCustomIDDispOneOrAll_1DD258(Poker *self, int id, int disp)
{
    int i;

    if (disp != 0) {
        if (id == POKER_ELEM_NUM) {
            for (i = 0; i < POKER_ELEM_NUM; i++) {
                if (i != 0)
                    CustomIDWork_SetDisp(&self->elem[i], 1);
            }
        } else if (id != 0) {
            CustomIDWork_SetDisp(&self->elem[id], 1);
        }
    } else {
        if (id == POKER_ELEM_NUM) {
            for (i = 0; i < POKER_ELEM_NUM; i++) {
                if (i != 0)
                    CustomIDWork_SetDisp(&self->elem[i], 0);
            }
        } else if (id != 0) {
            CustomIDWork_SetDisp(&self->elem[id], 0);
        }
    }
}

__attribute__((section(".text.SetCustomIDDispOneOrAll_1F4778")))
void SetCustomIDDispOneOrAll_1F4778(ColiseumEmDisp *self, int id, int on)
{
    if (on != 0) {
        if (id == COLISEUMEM_ELEM_NUM) {
            CustomIDWork *work = self->elem;
            int n;
            for (n = COLISEUMEM_ELEM_NUM - 1; n >= 0; n--) {
                CustomIDWork_SetDisp(work, 1);
                work++;
            }
        } else {
            CustomIDWork_SetDisp(&self->elem[id], 1);
        }
    } else {
        if (id == COLISEUMEM_ELEM_NUM) {
            CustomIDWork *work = self->elem;
            int n;
            for (n = COLISEUMEM_ELEM_NUM - 1; n >= 0; n--) {
                CustomIDWork_SetDisp(work, 0);
                work++;
            }
        } else {
            CustomIDWork_SetDisp(&self->elem[id], 0);
        }
    }
}

struct T32 { int v[8]; };


__attribute__((section(".text.SetCustomIDNumberIndexed_1DD648")))
int SetCustomIDNumberIndexed_1DD648(int a0, unsigned int a1, int a2) {
    unsigned int i = a1 & 0xFFFF;
    if (i < 8) {
        struct T32 buf;
        int t;
        buf = D_0042B5B0;
        t = buf.v[i] * 0x7C + 0x60;
        return CustomIDWork_SetNumber(a0 + t, a2);
    }
}
