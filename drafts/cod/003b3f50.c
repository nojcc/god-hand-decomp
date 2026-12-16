/* NON_MATCHING sceFsInit (ee-2.9-991111): code shape matches; retail computes the
 * D_00781740 address into s0/s1 before sceSifInitRpc (this swaps s0/s1), and the split asm pairs
 * the delay loop's lui 0x10 / addiu -1 as %hi/%lo of the auto symbol D_FFFFF, which no C source
 * reproduces. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct FsCdRpc {
    char pad00[0x24];
    void *server;                       /* 0x24 */
} FsCdRpc;

typedef struct FsFdRpc {
    int f0;
    int used;                           /* 0x04 */
    int f8;
    int fC;
} FsFdRpc;

/* The power-off callback record, as _sceFs_Poff_Intr (src/cod/003b3f08.c) reads it. */
typedef struct { void (*fn)(void *); void *arg; } PoffCb;

typedef struct FsRpcBuf {
    char *start;
    char *end;
} FsRpcBuf;

extern PoffCb D_00781740;
extern char D_00781700[];
extern FsCdRpc D_007816C0;
extern FsFdRpc D_007814C0[32];
extern int D_003FAEE8;
extern FsRpcBuf D_0077FF80;
extern char D_00780C40[];
extern char D_00780C00[];
extern char D_007816E8[];
extern int D_003FAEDC;
extern int D_003FAEE0;
extern void _sceFs_Rcv_Intr(void *pkt, void *data);
extern void _sceFs_Poff_Intr(int a0, PoffCb *cb);
extern int func_003B63A0(void);
extern int sceSifBindRpc(FsCdRpc *cd, unsigned int num, int mode);
extern void func_003B3858(void);
extern int WaitSema(int sema);
extern int SignalSema(int sema);
extern int sceFsSifCallRpc(FsCdRpc *cd, int fno, int mode, void *send, int ssize, void *recv,
                           int rsize, void *end, void *param, int pad);
extern void *memcpy(void *dst, const void *src, unsigned int n);

__attribute__((section(".text.sceFsInit")))
int sceFsInit(void)
{
    FsFdRpc *fd;
    int oldei;
    int ver;
    int i;

    sceSifInitRpc(0);
    D_00781740.fn = 0;
    D_00781740.arg = 0;
    oldei = func_003B63A0();
    func_003B2488(0x80000011, _sceFs_Rcv_Intr, D_00781700);
    func_003B2488(0x80000013, _sceFs_Poff_Intr, &D_00781740);
    if (oldei)
        EIntr();
    for (;;) {
        if (sceSifBindRpc(&D_007816C0, 0x80000001, 0) < 0)
            return -22;
        if (D_007816C0.server != 0)
            break;
        for (i = 0x100000; i != -1; i--)
            ;
    }
    func_003B3858();
    WaitSema(D_003FAEE8);
    for (fd = D_007814C0; fd < D_007814C0 + 32; fd++)
        fd->used = 0;
    SignalSema(D_003FAEE8);
    D_0077FF80.start = D_00780C40;
    D_0077FF80.end = D_00780C40 + 0x440;
    if (sceFsSifCallRpc(&D_007816C0, 0xFF, 0, &D_0077FF80, 8, D_00780C00, 8, 0, 0, 0) < 0)
        return 0xFFFEFFFF;
    memcpy(D_007816E8, (void *)((unsigned int)D_00780C00 | 0x20000000), 4);
    memcpy(&ver, (void *)((unsigned int)(D_00780C00 + 4) | 0x20000000), 4);
    D_003FAEDC = 1;
    D_003FAEE0 = ver == 2;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", sceFsInit);
#endif
