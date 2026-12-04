/* ee-2.9-991111 matched TU. */
#include "godhand/criStm.h"
#include "godhand/eeKernel.h"

typedef struct {
    int ssize;
    int esize;
    char *sbuf;
    char *ebuf;
    char sbuffer[64];
    char ebuffer[64];
} sceFsReadData;

typedef struct {
    char unk0[0xC];
    int slot;
} sceFsRcvArg;

#define SCEFS_CMD_READ     2
#define SCEFS_CMD_DREAD    11
#define SCEFS_CMD_GETSTAT  12

#define SCEFS_UNCACHED(p)  ((char *)((unsigned int)(p) | 0x20000000))

extern int D_003FAEE0;
extern int D_003FAED8;
extern char D_00780C40[][0x440];
extern volatile int D_003FAE58[32];

/* File-I/O RPC reply interrupt: copies the reply data to the caller and wakes or frees the request semaphore. */
__attribute__((section(".text._sceFs_Rcv_Intr")))
void _sceFs_Rcv_Intr(sceFsRcvArg *arg)
{
    int sema;
    int cmd;
    int *result;
    unsigned int resultSize;
    char *dst;
    unsigned int len;
    char *rcv;
    sceFsReadData *rd;
    char *buf;
    char *ubuf;
    int i;

    D_003FAED8 = (D_003FAEE0 != 0) ? arg->slot : 0;
    rcv = SCEFS_UNCACHED(D_00780C40[D_003FAED8]);
    __builtin_memcpy(&sema, rcv, sizeof(sema));
    __builtin_memcpy(&cmd, rcv + 4, sizeof(cmd));
    __builtin_memcpy(&result, rcv + 8, sizeof(result));
    __builtin_memcpy(&resultSize, rcv + 0xC, sizeof(resultSize));
    if (sema >= 0) {
        func_003A5148(result, rcv + 0x10, resultSize);
    }
    switch (cmd) {
    case SCEFS_CMD_READ:
        rd = (sceFsReadData *)(rcv + 0x14);
        if (rd->ssize > 0) {
            buf = rd->sbuf;
            ubuf = SCEFS_UNCACHED(buf);
            for (i = 0; i < rd->ssize; i++) {
                buf[i] = ubuf[i] = rd->sbuffer[i];
            }
        }
        if (rd->esize > 0) {
            buf = rd->ebuf;
            ubuf = SCEFS_UNCACHED(buf);
            for (i = 0; i < rd->esize; i++) {
                buf[i] = ubuf[i] = rd->ebuffer[i];
            }
        }
        break;
    case SCEFS_CMD_DREAD:
        if (*result > 0) {
            __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
            __builtin_memcpy(dst, rcv + 0x18, 0x144);
        }
        break;
    case SCEFS_CMD_GETSTAT:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(dst, rcv + 0x18, 0x40);
        break;
    case 23:
    case 25:
    case 26:
        __builtin_memcpy(&dst, rcv + 0x14, sizeof(dst));
        __builtin_memcpy(&len, rcv + 0x18, sizeof(len));
        if (len > 0x400) {
            len = 0x400;
        }
        func_003A5148(dst, rcv + 0x1C, len);
        break;
    }
    if (sema < 0) {
        sema = -sema;
        for (i = 0; i < 32; i++) {
            if (D_003FAE58[i] == sema) {
                D_003FAE58[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(sema);
    }
}
