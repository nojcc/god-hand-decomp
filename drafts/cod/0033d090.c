/* NON_MATCHING func_0033D090 (cygnus-2.96): matches only through reading the unsigned short ch[3]
 * field as int and as signed short to get lw 0xA0 + lh 0xA4. Moved back from src/cod on 2026-12-04
 * (review of work); config was {"path": "src/cod/0033d090.c", "compiler": "cygnus-2.96",
 * "c_flags_drop": ["-f=-freorder-blocks"]}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* cygnus-2.96 matched TU. */
#include "godhand/adxbMix.h"

/* Decode or supply the three ADXB decryption key halfwords for a stream. */
__attribute__((section(".text.func_0033D090")))
int func_0033D090(AdxbMix *mix, unsigned char kind, unsigned char sub, int name,
                  unsigned short *a, unsigned short *b, unsigned short *c)
{
    char buf[16];

    if (kind < ADXB_MIX_KIND_NUM) {
        *a = 0;
        *b = 0;
        *c = 0;
    } else if (sub >= ADXB_MIX_SUB_NUM) {
        func_003A6C58(buf, D_004568F8, name);
        func_0033C548(buf, 8, a, b, c);
    } else if (sub >= ADXB_MIX_SUB_ZERO) {
        /* 32-bit word + signed halfword check: retail emits lw 0xA0 + lh 0xA4
         * (ch[0..2] == 0 emits 3 lhu, 68 vs 64 words; omitting (short) emits lhu, 1 word off). */
        if (*(int *)mix->ch == 0 && (short)mix->ch[2] == 0) {
            mix->ch[0] = D_003E9D54;
            mix->ch[1] = D_003E9D56;
            mix->ch[2] = D_003E9D58;
        }
        *a = mix->ch[0];
        *b = mix->ch[1];
        *c = mix->ch[2];
    } else {
        *a = 0;
        *b = 0;
        *c = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_0033D090);
#endif
