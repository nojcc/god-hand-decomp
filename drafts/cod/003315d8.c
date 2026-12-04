/* cygnus-2.96, c_flags_drop -f=-freorder-blocks. */
#include "include_asm.h"
#include "godhand/iopReq.h"
#include "godhand/eeKernelFn.h"

/* NON_MATCHING func_003315D8 (cygnus-2.96): 69 vs 71 words. Retail reloads
 * D_003D8458 and D_003D845C at each test. Nothing in the ELF writes either
 * flag, so volatile on them would only steer the loads. */
#ifdef NON_MATCHING
extern int D_003D8458;
extern int D_003D845C;
extern volatile int D_003D8494;
extern char D_00453EE8[];

extern void Forward33B568_33B6A0(void);
extern void PushGlobalD8478History_331C78(int code);
extern int func_003999D0(void);
extern void Forward33B5C8_33B6D0(void);

/* Poll CD/DVD error status while an SRD read is active; record and report hard errors. */
__attribute__((section(".text.func_003315D8")))
int func_003315D8(IopReq *hst)
{
    int err;

    if (D_003D845C == 0) {
        return 0;
    }
    if (hst->state != 2) {
        return 0;
    }

    D_003D8464 = 1;
    if (D_003D8458 == 1) {
        Forward33B568_33B6A0();
        PushGlobalD8478History_331C78(0x1400);
        err = func_003999D0();
        PushGlobalD8478History_331C78(0x1401);
        Forward33B5C8_33B6D0();
    } else {
        PushGlobalD8478History_331C78(0x1500);
        err = func_003999D0();
        PushGlobalD8478History_331C78(0x1501);
    }

    D_003D8494 = err;
    D_003D8464 = 0;

    if (err != 0 && err != -1 && err != 0x20) {
        hst->err = err;
        func_003B1F28(D_00453EE8, err);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("nonmatching", func_003315D8);
#endif
