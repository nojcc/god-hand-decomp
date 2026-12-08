/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cSnd.h"
#include "godhand/CustomIDWork.h"

extern void CustomIDWork_ResetColorAnim(void *p);

__attribute__((section(".text.SetBlendField5F4_1C2C00")))
void SetBlendField5F4_1C2C00(void *a0)
{

    int s = *(short *)((char *)a0 + 0x5F4);
    if (s >= 0) {
        /* a0 is the object the sound follows; cSnd takes it as cObj * */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, s, (cObj *)a0, 0, 0, 0, 0);
    }
}

__attribute__((section(".text.SetBlendField5F6_1C2D60")))
void SetBlendField5F6_1C2D60(void *a0)
{

    int s = *(short *)((char *)a0 + 0x5F6);
    if (s >= 0) {
        /* a0 is the object the sound follows; cSnd takes it as cObj * */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, s, (cObj *)a0, 0, 0, 0, 0);
    }
}

__attribute__((section(".text.SetBlendField5B4_1D57A0")))
void SetBlendField5B4_1D57A0(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x5B4 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x5B4), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x5B4);
    }
}

__attribute__((section(".text.SetBlendField4BC_1D5848")))
void SetBlendField4BC_1D5848(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x4BC */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x4BC), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x4BC);
    }
}

__attribute__((section(".text.SetBlendField6AC_1D58F0")))
void SetBlendField6AC_1D58F0(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x6AC */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x6AC), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x6AC);
    }
}

__attribute__((section(".text.SetBlendField105C_1D5998")))
void SetBlendField105C_1D5998(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x105C */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x105C), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x105C);
    }
}

__attribute__((section(".text.SetBlendField3C4_1D5A40")))
void SetBlendField3C4_1D5A40(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x3C4 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x3C4), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x3C4);
    }
}

__attribute__((section(".text.SetBlendField2CC_1D5AE8")))
void SetBlendField2CC_1D5AE8(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x2CC */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x2CC), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x2CC);
    }
}

__attribute__((section(".text.SetBlendField820_1D5B90")))
void SetBlendField820_1D5B90(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x820 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x820), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x820);
    }
}

__attribute__((section(".text.SetBlendField1D4_1DDB10")))
void SetBlendField1D4_1DDB10(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x1D4 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x1D4), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x1D4);
    }
}

__attribute__((section(".text.SetBlendField348_1DDBB8")))
void SetBlendField348_1DDBB8(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x348 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x348), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x348);
    }
}

__attribute__((section(".text.SetBlendField4BCColor_1DDC60")))
void SetBlendField4BCColor_1DDC60(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x4BC */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x4BC), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x4BC);
    }
}

__attribute__((section(".text.SetBlendField630_1DDD08")))
void SetBlendField630_1DDD08(void *a0, int a1, int a2)
{
    if (a1) {
        COL from, to;

        from.r = 0x60;
        from.g = 0x60;
        from.b = 0x60;
        from.a = 0x50;
        to.r = 0xA0;
        to.g = 0xA0;
        to.b = 0xA0;
        to.a = 0x80;
        /* a0 has no record type yet; its CustomIDWork sits at 0x630 */
        CustomIDWork_SetColorAnimSin((CustomIDWork *)((char *)a0 + 0x630), from, to, 3);
    } else {
        CustomIDWork_ResetColorAnim((char *)a0 + 0x630);
    }
}

}
