/* NON_MATCHING func_002A4FD8 (sn-2.95.3-136): matches only through the u64 bitfield record Tex0Bits
 * (bitfields are banned). Moved back from src/cod on 2026-12-04 (review of work); config was
 * {"path": "src/cod/002a4fd8.c", "compiler": "sn-2.95.3-136", "as": "sn"}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/cFont.h"
#include "godhand/gsPacket.h"

typedef unsigned long u64;
typedef unsigned int u32;
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u64 dmaTag;
    u32 vif0;
    u32 vif1;
} DmaVif;

typedef struct {
    u64 lo;
    u64 hi;
} Qw64;

typedef struct {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
} Tex0Bits;

typedef struct {
    DmaVif dv0;         /* 0x000 */
    u128 tex1[5];       /* 0x010 */
    DmaVif dv1;         /* 0x060 */
    DmaVif dv2;         /* 0x070 */
    Qw64 gif0;          /* 0x080 */
    Qw64 ad0;           /* 0x090 */
    DmaVif dv3;         /* 0x0A0 */
    u128 tex2[5];       /* 0x0B0 */
    DmaVif dv4;         /* 0x100 */
    DmaVif dv5;         /* 0x110 */
    Qw64 gif1;          /* 0x120 */
    Qw64 ad1;           /* 0x130 */
    DmaVif dv6;         /* 0x140 */
    Qw64 gif2;          /* 0x150 */
    Qw64 ad2;           /* 0x160 */
    Qw64 ad3;           /* 0x170 */
    Qw64 ad4;           /* 0x180 */
    Qw64 ad5;           /* 0x190 */
    Qw64 ad6;           /* 0x1A0 */
    Qw64 ad7;           /* 0x1B0 */
} FontTexPkt;           /* 0x1C0 */

extern void *func_002A4F30(cFont *self, unsigned int amt);

/* Build the 0x1C0-byte DMA/GIF packet that uploads slotIdx's image and CLUT
 * into GS VRAM (TBP0 += 0x3B00, CBP = 0x1CF0) and configures ALPHA/TEST/TEX0,
 * then records slotIdx in self->state.mode. */
__attribute__((section(".text.func_002A4FD8")))
void func_002A4FD8(cFont *self, int slotIdx)
{
    FontTexPkt *pkt;
    cFontTexRes *res;
    cFontTexEnt *ent1;
    cFontTexEnt *ent2;
    char *t;
    Tex0Bits tex0;

    pkt = (FontTexPkt *)func_002A4F30(self, sizeof(FontTexPkt));
    if (pkt == 0) {
        return;
    }

    res = self->slot[slotIdx].res;
    ent1 = (cFontTexEnt *)((char *)res + res->offA);
    ent2 = (cFontTexEnt *)((char *)res + res->offB);

    t = (char *)ent1->addr;
    pkt->dv0.dmaTag = 0x10000005UL;
    pkt->dv0.vif0 = 0x11000000U;
    pkt->dv0.vif1 = 0x50000005U;
    pkt->tex1[0] = *(u128 *)(t + 0x00);
    *(u64 *)&pkt->tex1[0] = 0x1000000000008004UL;
    pkt->tex1[1] = *(u128 *)(t + 0x10);
    *(u32 *)((char *)&pkt->tex1[1] + 4) += 0x3B00;
    pkt->tex1[2] = *(u128 *)(t + 0x20);
    pkt->tex1[3] = *(u128 *)(t + 0x30);
    pkt->tex1[4] = *(u128 *)(t + 0x40);
    pkt->dv1.dmaTag = 0x30000000UL | (((*(u32 *)(t + 0x50)) & 0x7FFF) + 1) |
                      ((u64)((u32)(t + 0x50) & 0x0FFFFFFFU) << 32);
    pkt->dv1.vif0 = 0x11000000U;
    pkt->dv1.vif1 = 0x50000000U | (((*(u32 *)(t + 0x50)) & 0x7FFF) + 1);

    pkt->dv2.dmaTag = 0x10000002UL;
    pkt->dv2.vif0 = 0;
    pkt->dv2.vif1 = 0x50000002U;
    pkt->gif0.lo = 0x1000000000008001UL;
    pkt->gif0.hi = 0xE;
    pkt->ad0.lo = GS_TEXFLUSH_DATA;
    pkt->ad0.hi = GS_TEXFLUSH;

    t = (char *)ent2->addr;
    pkt->dv3.dmaTag = 0x10000005UL;
    pkt->dv3.vif0 = 0x11000000U;
    pkt->dv3.vif1 = 0x50000005U;
    pkt->tex2[0] = *(u128 *)(t + 0x00);
    *(u64 *)&pkt->tex2[0] = 0x1000000000008004UL;
    pkt->tex2[1] = *(u128 *)(t + 0x10);
    *(u32 *)((char *)&pkt->tex2[1] + 4) = 0x1CF0;
    pkt->tex2[2] = *(u128 *)(t + 0x20);
    pkt->tex2[3] = *(u128 *)(t + 0x30);
    pkt->tex2[4] = *(u128 *)(t + 0x40);
    pkt->dv4.dmaTag = 0x30000000UL | (((*(u32 *)(t + 0x50)) & 0x7FFF) + 1) |
                      ((u64)((u32)(t + 0x50) & 0x0FFFFFFFU) << 32);
    pkt->dv4.vif0 = 0x11000000U;
    pkt->dv4.vif1 = 0x50000000U | (((*(u32 *)(t + 0x50)) & 0x7FFF) + 1);

    pkt->dv5.dmaTag = 0x10000002UL;
    pkt->dv5.vif0 = 0;
    pkt->dv5.vif1 = 0x50000002U;
    pkt->gif1.lo = 0x1000000000008001UL;
    pkt->gif1.hi = 0xE;
    pkt->ad1.lo = GS_TEXFLUSH_DATA;
    pkt->ad1.hi = GS_TEXFLUSH;

    /* Load and patch TEX0 before dv6; (u64) avoids 32-bit sign-extension shifts. */
    tex0 = *(Tex0Bits *)((char *)res + 0x20);
    tex0.TBP0 = (u64)tex0.TBP0 + 0x3B00;
    tex0.CBP = 0x1CF0;
    tex0.TCC = 1;

    pkt->dv6.dmaTag = 0x10000007UL;
    pkt->dv6.vif0 = 0x11000000U;
    pkt->dv6.vif1 = 0x50000007U;
    pkt->gif2.lo = 0x1000000000008006UL;
    pkt->gif2.hi = 0xE;
    pkt->ad2.lo = GS_TEXFLUSH_DATA;
    pkt->ad2.hi = GS_TEXFLUSH;
    pkt->ad3.lo = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->ad3.hi = 0x42;
    pkt->ad4.lo = GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, GS_ZTST_ALWAYS);
    pkt->ad4.hi = 0x47;
    pkt->ad5.lo = 0;
    pkt->ad5.hi = 0x08;
    pkt->ad6.lo = *(u64 *)&tex0;
    pkt->ad6.hi = 0x06;
    pkt->ad7.lo = 0;
    pkt->ad7.hi = 0x14;

    self->state.mode = slotIdx;
}
#else
INCLUDE_ASM("asm/nonmatching", func_002A4FD8);
#endif
