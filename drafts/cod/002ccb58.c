/* sn-2.95.3-136 */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cSnd.h"

/* Before cSndBgmNode_Fade's state machine (001f5a98.c:121): keep the last weight, then flag the
 * node (flags bit 3) while it is the BGM cSnd is playing (bank and request, 0x2CCB70..0x2CCB88)
 * and take that BGM's weight. Otherwise clear the flag and reload the weight through link. Returns
 * 1 while it is the playing BGM, else whether the flag was set.
 * Differs from retail in register choice: retail keeps the constant 1 in a1 for the compare and the
 * else path's start value (movz at 0x2CCBD8), and puts the link reload after a second return. */
__attribute__((section(".text.func_002CCB58")))
int func_002CCB58(cSndBgmNode *node)
{
    cSnd *snd = &D_005FEE00;
    int req = node->reqNo;
    int match;
    int ret;

    node->prevWt = node->saveWt;
    match = node->bank - 0x80 == snd->curBank && req == snd->curReq;
    if (match == 1) {
        node->flags |= 8;
        node->saveWt = snd->curWt;
        ret = 1;
    } else {
        unsigned int f = node->flags;

        ret = 1;
        node->flags = f & ~8;
        if (!(f & 8))
            ret = 0;
        if (node->link == 0)
            return ret;
        node->saveWt = node->link[1];
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatching", func_002CCB58);
#endif
