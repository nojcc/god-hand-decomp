/* NON_MATCHING func_002E9808 (sn-2.95.3-136): matches only through a (void)self; read; without it
 * the body is 1 instruction long (186 for 185). Moved back from src/cod on 2026-12-04 (review of
 * work); config was {"path": "src/cod/002e9808.c", "compiler": "sn-2.95.3-136", "as": "sn"}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/drawQueue.h"
#include "godhand/gsPacket.h"

/* Steering: duplicating r=g=b=0 and qwc=0x10 inside each switch arm reproduces
 * retail's per-arm clear-color/size assignments (moving qwc out gives 184/185w
 * and 159 diffs; moving r/g/b out gives 174/185w and 169 diffs). */
__attribute__((section(".text.func_002E9808")))
void func_002E9808(void *self, int list, int pos, int mode)
{
    unsigned int fbp;
    unsigned char r, g, b;
    unsigned char *p;
    unsigned long *q;
    unsigned char *end;
    int qwc;

    (void)self;
    switch (mode) {
    case 1:
        fbp = 0x3A00;
        b = 0;
        g = 0;
        r = 0;
        qwc = 0x10;
        break;
    case 2:
        fbp = 0x3B00;
        b = 0;
        g = 0;
        r = 0;
        qwc = 0x10;
        break;
    default:
        fbp = 0x3900;
        b = 0;
        g = 0;
        r = 0;
        qwc = 0x10;
        break;
    }

    p = (unsigned char *)PostInc_D_00566E10_0015B0F0_15B0F0(qwc << 4);
    if (p == 0) {
        return;
    }

    *(unsigned int *)p = 0x10000000U;
    *(unsigned long *)(p + 0x08) = 0;
    *(unsigned long *)(p + 0x10) = 0;
    *(unsigned long *)(p + 0x18) = 0x5000000500000000UL;
    *(unsigned long *)(p + 0x20) = 0x1000000000008004UL;
    *(unsigned long *)(p + 0x28) = 0xE;
    *(unsigned long *)(p + 0x30) = GS_SET_FRAME(fbp >> 5, 2, 0, 0);
    *(unsigned long *)(p + 0x38) = 0x4C;
    *(unsigned long *)(p + 0x40) = 0x13A0000F8UL;
    *(unsigned long *)(p + 0x48) = 0x4E;
    *(unsigned long *)(p + 0x50) = 0x30000UL;
    *(unsigned long *)(p + 0x58) = 0x47;
    *(unsigned long *)(p + 0x60) = 0x8000000044UL;
    *(unsigned long *)(p + 0x68) = 0x42;
    *(unsigned long *)(p + 0x70) = 0;
    *(unsigned long *)(p + 0x78) = 0x5000000400000000UL;

    q = (unsigned long *)(p + 0x80);
    q[0] = 0x4400000000000001UL;
    q[1] = 0x5510UL;
    q[2] = 6UL;
    q[3] = (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16) |
           0x3F80000000000000UL;
    q[4] = ((unsigned long)((0x800 - D_003C118C / 2) << 4) << 16) |
           (unsigned long)((0x800 - D_003C1180 / 2) << 4) | 0xFFFF00000000UL;
    q[5] = ((unsigned long)((0x880 - D_003C118C / 2) << 4) << 16) |
           (unsigned long)((0x880 - D_003C1180 / 2) << 4) | 0xFFFF00000000UL;

    *(unsigned long *)(p + 0xB0) = 0x0400000000008000UL;
    *(unsigned long *)(p + 0xB8) = 0;
    *(unsigned long *)(p + 0xC0) = 0;
    *(unsigned long *)(p + 0xC8) = 0x5000000400000000UL;
    *(unsigned long *)(p + 0xD0) = 0x1000000000008003UL;
    *(unsigned long *)(p + 0xD8) = 0xE;
    *(unsigned long *)(p + 0xE0) = GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0);
    *(unsigned long *)(p + 0xE8) = 0x4C;
    *(unsigned long *)(p + 0xF0) = 0x3A0000F8UL;
    *(unsigned long *)(p + 0xF8) = 0x4E;
    *(unsigned long *)(p + 0x100) = 0;
    *(unsigned long *)(p + 0x108) = GS_TEXFLUSH;
    end = p + 0x110;

    *(unsigned short *)p = (unsigned short)((end - p - 0x10) >> 4);
    func_0031A650(D_00754C80, list, pos, p, 0);
}
#else
INCLUDE_ASM("asm/nonmatching", func_002E9808);
#endif
