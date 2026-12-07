/* NON_MATCHING SFADXT_Create: open the ADX stream for a handle: create the ADXT on the work at
 * 0x35B0, map its buffer, fill the callback table at 0x365C, then start it. The inline setter gives
 * retail's register for every callback address. Left: retail forms cb (s1+0x365C) between the low
 * halves and loads adxt->id only after the 0x2114 and 0x14 stores; int-typed fields keep the load
 * late but reshuffle the registers. */
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct AdxOpenInfo {
    int a;      /* 0x00 */
    int b;      /* 0x04 */
    int c;      /* 0x08 */
} AdxOpenInfo;

typedef struct AdxOpenRec {
    void *adxt; /* 0x00 */
    int span;   /* 0x04 */
} AdxOpenRec;

typedef struct AdxOpenAdxt {
    char pad0[0xC];
    int id;     /* 0x0C */
} AdxOpenAdxt;

typedef struct AdxOpenCb {
    int id;
    void *fn[5];
} AdxOpenCb;

typedef struct AdxOpenHn {
    char pad0[0x2004];
    AdxOpenRec *rec;             /* 0x2004 */
    char pad2008[0x2114 - 0x2008];
    AdxOpenCb *cb;               /* 0x2114 */
    char pad2118[0x35A8 - 0x2118];
    AdxOpenRec recbuf;           /* 0x35A8 */
    AdxOpenInfo info;            /* 0x35B0 */
    char pad35BC[0x365C - 0x35BC];
    AdxOpenCb cbbuf;             /* 0x365C */
} AdxOpenHn;

extern int GetArrayElemA0C_35A1C8(AdxOpenHn *hn, int idx);
extern int func_0034ADB8(AdxOpenHn *hn, AdxOpenRec *rec);
extern AdxOpenAdxt *sfadxt_CreateEx(AdxOpenInfo *info);
extern int func_003395A0(int a, int b, int c);
extern int func_0034DD70(AdxOpenHn *hn, int code);
extern void func_00329D38(AdxOpenAdxt *adxt, int span);
extern void sfadxt_WaitStart(AdxOpenHn *hn, int on);
extern void sfadxt_SetTimeFn(AdxOpenHn *hn);
extern void func_00349BA8(int a0, int a1, int a2);
extern void func_00349BC8(int a0, int a1);
extern void func_00349BE8(int a0, int a1);
extern void func_00349C08(int a0);
extern void TargetOwner_setLogScaleValue(int a0);

static inline void SetCb34AC60(AdxOpenCb *cb, int id, void *f0, void *f1, void *f2, void *f3,
                               void *f4) {
    cb->id = id;
    cb->fn[0] = f0;
    cb->fn[1] = f1;
    cb->fn[2] = f2;
    cb->fn[3] = f3;
    cb->fn[4] = f4;
}

int SFADXT_Create(AdxOpenHn *hn)
{
    AdxOpenInfo *info = &hn->info;
    AdxOpenRec *rec = &hn->recbuf;
    AdxOpenAdxt *adxt;
    AdxOpenCb *cb;
    int span;
    int r;

    if (GetArrayElemA0C_35A1C8(hn, 6) == 0)
        return 0;
    hn->rec = rec;
    r = func_0034ADB8(hn, rec);
    if (r != 0)
        return r;
    adxt = sfadxt_CreateEx(info);
    if (adxt == 0)
        return func_0034DD70(0, (int)0xFF000C04u);
    span = func_003395A0(info->c, info->a, info->b);
    cb = &hn->cbbuf;
    if (span == 0)
        return func_0034DD70(0, (int)0xFF000C05u);
    rec->span = span;
    rec->adxt = adxt;
    hn->cb = cb;
    SetCb34AC60(cb, adxt->id, func_00349BA8, func_00349BC8, func_00349BE8, func_00349C08,
                TargetOwner_setLogScaleValue);
    func_00329D38(adxt, span);
    sfadxt_WaitStart(hn, 1);
    sfadxt_SetTimeFn(hn);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", SFADXT_Create);
#endif
