/* NON_MATCHING func_00347AF8 (cygnus-2.96): retail puts buf in s0 and hn (then hn->sj) in s1;
 * ours gives hn/sj s0 and buf s1. Retail also loads buf and size into $a1/$a2 for
 * func_003247D0, which main declares with one parameter. */
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct {
    char pad0[0x48];
    int sj; /* 0x48 */
    char pad4C[0x1A4 - 0x4C];
    int type; /* 0x1A4 */
} SfdHn;
extern char D_00459040[];
extern char D_00459070[];
extern int GetField0OrZero_346828(SfdHn *hn);
extern void MWSFSVM_Error(char *msg);
extern int ADXF_GetFnameRangeEx(int buf, int size, int type, int *a, int *b, int *c);
extern int func_003247D0(int buf);
extern void func_00335638(int sj, int hdr, int a, int b, int c);

__attribute__((section(".text.func_00347AF8")))
void func_00347AF8(SfdHn *hn, int buf, int size)
{
    int sj;
    int a, b, c;

    if (GetField0OrZero_346828(hn) != 1) {
        MWSFSVM_Error(D_00459040);
        return;
    }
    sj = hn->sj;
    if (ADXF_GetFnameRangeEx(buf, size, hn->type, &a, &b, &c) == 0) {
        func_00335638(sj, func_003247D0(buf), a, b, c);
        return;
    }
    MWSFSVM_Error(D_00459070);
}
#else
INCLUDE_ASM("asm/nonmatching", func_00347AF8);
#endif
