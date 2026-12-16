/* NON_MATCHING SVM_Finish (cygnus-2.96): retail reloads the count after storing it, where cc1
 * tests the decremented register, and places the early return after the tail call. */
#include "include_asm.h"
#include "godhand/globals.h"
#include "godhand/criStm.h"

#ifdef NON_MATCHING
extern void func_0033BDD8(void);
extern char D_007588B0[8];

/* Drops the init count (D_003E9944); the last finish clears the callback tables and the eight
 * bytes at D_007588B0. */
__attribute__((section(".text.SVM_Finish")))
void SVM_Finish(void)
{
    D_003E9944 -= 1;
    if (D_003E9944 == 0) {
        func_0033BDD8();
        func_003A52F0(D_007588B0, 0, 8);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", SVM_Finish);
#endif
