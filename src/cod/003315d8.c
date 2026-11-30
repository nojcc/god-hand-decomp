/* cygnus-2.96 matched TU. */

typedef struct SrdHst331 {
    char unk00[2];
    signed char stat;       /* 0x02 */
    char unk03[0x34 - 0x03];
    int err;                /* 0x34 */
} SrdHst331;

extern volatile int D_003D845C;
extern volatile int D_003D8464;
extern volatile int D_003D8458;
extern volatile int D_003D8494;
extern char D_00453EE8[];

extern void Forward33B568_33B6A0(void);
extern void PushGlobalD8478History_331C78(int code);
extern int func_003999D0(void);
extern void Forward33B5C8_33B6D0(void);
extern void func_003B1F28(const char *fmt, int err);

/* Poll CD/DVD error status while an SRD read is active; record and report hard errors. */
__attribute__((section(".text.func_003315D8")))
int func_003315D8(SrdHst331 *hst)
{
    int err;

    if (D_003D845C == 0) {
        return 0;
    }
    if (hst->stat != 2) {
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
