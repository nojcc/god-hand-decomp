/* cygnus-2.96 matched TU. */
#include "godhand/adxmThread.h"

/* Raise the stop request of every ADX server thread (sd 1 to each, 0x3257FC..0x325814). */
__attribute__((section(".text.func_003257C8")))
void func_003257C8(void)
{
    D_003C8158 = 1;
    D_003C8168 = 1;
    D_003C8178 = 1;
    D_003C8188 = 1;
    D_003C8198 = 1;
    D_003C81A8 = 1;
}
