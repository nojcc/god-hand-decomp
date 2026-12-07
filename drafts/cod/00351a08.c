/* Reading total into a local fixes the load order (24) but not the saved-register swap;
 * all-through-hn and positive-test forms worse. */
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct {
    char pad0[0xC];
    void *vtbl;      /* 0x0C */
} SfDev;

typedef struct {
    char pad0[0x164];
    int start;       /* 0x164 (0xE94 in the handle) */
    char pad168[0x1F0 - 0x168];
    int total;       /* 0x1F0 (0xF20 in the handle) */
} SfTime;

typedef struct {
    SfDev *dev;      /* 0x000 */
    char pad4[0xD30 - 4];
    SfTime tm;       /* 0xD30 */
} SfHn;

extern char D_004593D8[];
extern int SFCON_ReadTotSmplQue(SfHn *hn, int *pos, int *rate);
extern int UTY_MulDiv(int pos, int a, int rate);

int sfmpv_CalcAudioTotTime(SfHn *hn)
{
    SfTime *tm = &hn->tm;
    int t[2];
    int r;

    if (hn->dev->vtbl != D_004593D8) {
        t[0] = 0;
        t[1] = 44100;
    } else if (SFCON_ReadTotSmplQue(hn, &t[0], &t[1]) == 0) {
        return -1;
    }
    tm->total += t[0];
    r = UTY_MulDiv(tm->total, *(int *)((char *)hn + 0xD94), t[1]) - tm->start;
    return r < 0 ? 0 : r;
}
#else
INCLUDE_ASM("asm/nonmatching", sfmpv_CalcAudioTotTime);
#endif
