/* NON_MATCHING RoundFloat (sn-2.95.3-136, as sn): retail keeps the truncated int in an FPU
 * register (cvt.w.s then cvt.s.w, at 0x1574AC and 0x1574B8); (float)(int)x goes through a GPR
 * (trunc.w.s, mfc1, mtc1). */
#include "include_asm.h"

#ifdef NON_MATCHING

/* x rounded to the nearest multiple of scale, halves rounding up. */
__attribute__((section(".text.RoundFloat")))
float RoundFloat(float x, float scale)
{
    float frac;
    float i;

    x *= 1.0f / scale;
    frac = x - (float)(int)x;
    i = (float)(int)x;
    if (0.5f <= frac) {
        return (i + 1.0f) * scale;
    }
    return i * scale;
}
#else
INCLUDE_ASM("asm/nonmatching", RoundFloat);
#endif
