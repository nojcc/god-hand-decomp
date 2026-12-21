/* NON_MATCHING func_00377FA0 (sn-2.95.3-136): retail reads the seed three times (0x377FA8,
 * 0x377FAC, 0x377FB4) and returns the low byte of the new seed from a copy ($a0, 0x377FE4); this C
 * shares the second and third reads and stores in both arms. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/sndTiming.h"

__attribute__((section(".text.func_00377FA0")))
int func_00377FA0(void)
{
    int hi = (short)(D_0076A790.unk20 * 3) >> 8;
    short r = (((unsigned short)D_0076A790.unk20 + hi) & 0xFF) | ((hi & 0xFF) << 8);

    if ((unsigned short)D_0076A790.unk20 == r)
        D_0076A790.unk20 = (unsigned short)D_0076A790.unk20 + 1;
    else
        D_0076A790.unk20 = r;
    return r & 0xFF;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00377FA0);
#endif
