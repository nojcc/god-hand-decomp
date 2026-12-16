/* NON_MATCHING ADXB_ExecHndl (cygnus-2.96): retail tests the formats in source order, each test a
 * bnel whose delay slot loads the next format, and loads the hook in the delay slot of each arm's
 * branch to the end; this build starts with a beq and lays the arms out in another order, and a
 * switch or reading fmt at each test does not bring retail's layout back. */
#include "include_asm.h"
#include "godhand/adxbObj.h"

#ifdef NON_MATCHING
/* Runs one decode step with the parser for the stream's format (none, AIFF, the two ADX kinds,
 * AIX, WAV or Sofdec; any other format runs nothing), then the scaled field call when a hook is
 * set. */
__attribute__((section(".text.ADXB_ExecHndl")))
void ADXB_ExecHndl(AdxbDisp *adx)
{
    short fmt = adx->fmt;

    if (fmt == ADXB_FMT_NONE) {
        ADXB_ExecOneAdx(adx);
    } else if (fmt == ADXB_FMT_WAV) {
        Tramp_003E9D30_0033C4C0(adx);
    } else if (fmt == ADXB_FMT_ADX_A) {
        func_0033DBD8(adx);
    } else if (fmt == ADXB_FMT_ADX_B) {
        ADXB_ExecOneAiff(adx);
    } else if (fmt == ADXB_FMT_AIX) {
        func_00341EC0(adx);
    } else if (fmt == ADXB_FMT_AIFF) {
        func_0033E5C0(adx);
    } else if (fmt == ADXB_FMT_SOFDEC) {
        ADXB_ExecOneAc3(adx);
    }
    if (adx->hook != 0) {
        Obj0000_Call_FnFC_Field_100_94_90_Scaled(adx);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", ADXB_ExecHndl);
#endif
