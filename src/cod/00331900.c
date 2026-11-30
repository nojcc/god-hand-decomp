/* cygnus-2.96 matched TU. */

typedef struct SrdHst {
    char unk00[2];
    signed char stat;       /* 0x02 */
    char unk03;
    int req;                /* 0x04 */
    char unk08[0x10];
    void *buf;              /* 0x18 */
    int unk1C;
    int size;               /* 0x20 */
    int unk24;
    long long off;          /* 0x28 */
    int fd;                 /* 0x30 */
    int err;                /* 0x34 */
} SrdHst;

extern volatile int D_003D8468;
extern int D_003D846C;
extern void srd_wait_hst(SrdHst *hst);
extern void PushGlobalD8478History_331C78(int code);
extern long long func_00331DB8(int fd, long long pos, int whence);
extern long long func_00331FA8(int fd, void *buf, int size);
extern int func_00331E70(int fd, int mode, int *res);

/* Step the SRD host-file read state machine: cancel, seek/read, and poll async completion. */
__attribute__((section(".text.srd_exec_hst")))
void srd_exec_hst(SrdHst *hst)
{
    int res;

    if (hst->req == 1) {
        switch (hst->stat) {
        case 0:
            break;
        case 2:
            srd_wait_hst(hst);
            hst->stat = 0;
            D_003D846C++;
        case 1:
        case 3:
        case 9:
            hst->stat = 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        hst->req = 0;
    }

    if (hst->stat == 1) {
        long long ret;
        PushGlobalD8478History_331C78(0x2000);
        ret = func_00331DB8(hst->fd, hst->off << 11, 0);
        PushGlobalD8478History_331C78(0x2001);
        if (ret < 0) {
            hst->stat = 9;
            hst->err = (int)ret;
        }
        PushGlobalD8478History_331C78(0x2100);
        ret = func_00331FA8(hst->fd, hst->buf, hst->size);
        PushGlobalD8478History_331C78(0x2101);
        if (ret >= 0) {
            hst->stat = 2;
            D_003D8468++;
        } else {
            hst->stat = 9;
            hst->err = (int)ret;
        }
    }

    if (hst->stat == 2) {
        int r;
        PushGlobalD8478History_331C78(0x2200);
        r = func_00331E70(hst->fd, 1, &res);
        if (r < 0) {
            PushGlobalD8478History_331C78(0x2201);
            hst->stat = 9;
            hst->err = -1;
        } else {
            PushGlobalD8478History_331C78(0x2202);
            if (res == 0) {
                hst->stat = 3;
                D_003D846C++;
            }
        }
    }
}
