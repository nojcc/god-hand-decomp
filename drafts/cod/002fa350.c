/* NON_MATCHING func_002FA350 and func_002FA3E0 (sn-2.95.3-136, as sn, fp_hazard_rules fdiv):
 * each scales *p by 100, rounds it up to an int and offsets it by a scaled global (0x2FA350).
 * Retail stores the product, reloads *p (0x2FA37C) and converts in place (cvt.w.s $f0, $f0 at
 * 0x2FA368); cc1 keeps the product in a register and converts into a second one. */
#include "include_asm.h"
#include "godhand/globals.h"

#ifdef NON_MATCHING

__attribute__((section(".text.func_002FA350")))
void func_002FA350(float *p)
{
    int i;

    *p *= 100.0f;
    i = *p;
    if (*p - (float)i != 0.0f) {
        i++;
    }
    *p = (float)(i + (int)(D_00741DC0 * D_00747A14 * 100.0f)) / 100.0f;
}

__attribute__((section(".text.func_002FA3E0")))
void func_002FA3E0(float *p)
{
    int i;

    *p *= 100.0f;
    i = *p;
    if (*p - (float)i != 0.0f) {
        i++;
    }
    *p = (float)(i - (int)(D_00741DC0 * D_00747A14 * 100.0f)) / 100.0f;
}

#else

INCLUDE_ASM("asm/nonmatching", func_002FA350);
INCLUDE_ASM("asm/nonmatching", func_002FA3E0);

#endif
