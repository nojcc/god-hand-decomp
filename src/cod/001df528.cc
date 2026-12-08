/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/globals.h"
#include "godhand/PanelObj.h"
#include "godhand/CustomIDWork.h"

extern void CustomIDWork_SetOffsetPosX(void *a0, int a1);
extern void CustomIDWork_SetMoveOffsetPosX(void *a0, int a1, int a2, int a3);
extern void func_001DEE60(void *a0, int a1, int a2);

/* sn-2.95.3-136 matched TU. */






typedef struct { int w[3]; } T12;


__attribute__((section(".text.func_001DF528")))
void func_001DF528(char *s3, unsigned char idx, unsigned short mode) {
    T12 arr;
    unsigned int i;

    if (idx < 3) {
        arr = *(T12 *)D_0042B6B8;
        for (i = 0; i < 3; i++) {
            func_001DEE60(s3, arr.w[i], 0);
        }
        switch (mode) {
        default:
        case 0:
            CustomIDWork_SetOffsetPosX(s3 + (arr.w[idx] * 0x7C + 0x60), -0x1C2);
            break;
        case 1:
            CustomIDWork_SetOffsetPosX(s3 + (arr.w[idx] * 0x7C + 0x60), 0);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 2:
            CustomIDWork_SetMoveOffsetPosX(s3 + (arr.w[idx] * 0x7C + 0x60), -0x1C2, 0, 0xA);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 3:
            CustomIDWork_SetMoveOffsetPosX(s3 + (arr.w[idx] * 0x7C + 0x60), 0, 0x1C2, 0xA);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        case 4: {
            CustomIDWork *q;
            {
            COL from, to;
            from.b = 0x80;
            from.g = 0x80;
            from.r = 0x80;
            from.a = 0;
            to.b = 0x80;
            to.g = 0x80;
            to.r = 0x80;
            to.a = 0x80;
            /* the panel has no record type yet; its 0x7C-byte CustomIDWorks start at 0x60 */
            q = (CustomIDWork *)(s3 + (arr.w[idx] * 0x7C + 0x60));
            CustomIDWork_SetColorAnimNormal_2D68D8(q, from, to, 8);
            }
            CustomIDWork_SetOffsetPosX(s3 + (arr.w[idx] * 0x7C + 0x60), 0);
            func_001DEE60(s3, arr.w[idx], 1);
            break;
        }
        }
    }
}

}
