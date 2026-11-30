/* cygnus-2.96 matched TU. */

typedef struct SrdDvd331 {
    char unk00[2];
    signed char stat;       /* 0x02 */
    char unk03;
    int req;                /* 0x04 */
    unsigned int lsn;       /* 0x08 */
    unsigned int sectors;   /* 0x0C */
    void *buf;              /* 0x10 */
    unsigned char mode[4];  /* 0x14 */
    char unk18[0x34 - 0x18];
    int err;                /* 0x34 */
} SrdDvd331;

extern volatile int D_003D8464;
extern volatile int D_003D8468;
extern volatile int D_003D846C;
extern int D_003D8498;
extern unsigned char D_003D849C;
extern char D_00453F18[];

extern void PushGlobalD8478History_331C78(int code);
extern int func_00399B20(void);
extern void func_003B1F28(const char *fmt, int val);
extern int func_00398DA0(int mode);
extern int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, void *mode);
extern int func_003315D8(SrdDvd331 *hst);

/* Step the SRD DVD read state machine: handle cancel requests, kick sceCdRead, and poll completion. */
__attribute__((section(".text.func_00331718")))
void func_00331718(SrdDvd331 *hst)
{
    int ret;

    if (hst->req == 1) {
        switch (hst->stat) {
        case 0:
            break;
        case 2:
            PushGlobalD8478History_331C78(0x1600);
            ret = func_00399B20();
            PushGlobalD8478History_331C78(0x1601);
            if (ret == 0) {
                func_003B1F28(D_00453F18, D_003D8464);
            }
            PushGlobalD8478History_331C78(0x1700);
            func_00398DA0(0);
            PushGlobalD8478History_331C78(0x1701);
            hst->stat = 0;
            D_003D846C++;
            break;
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
        default:
            break;
        }
        hst->req = 0;
    }

    if (hst->stat == 1) {
        PushGlobalD8478History_331C78(0x1800);
        if (D_003D8498 == 1) {
            hst->mode[1] = D_003D849C;
        }
        ret = sceCdRead(hst->lsn, hst->sectors, hst->buf, hst->mode);
        PushGlobalD8478History_331C78(0x1801);
        if (ret == 1) {
            D_003D8468++;
            hst->stat = 2;
        } else {
            hst->stat = 9;
            hst->err = -1;
        }
    }

    if (hst->stat == 2) {
        PushGlobalD8478History_331C78(0x1900);
        ret = func_00398DA0(1);
        PushGlobalD8478History_331C78(0x1901);
        {
            int err = func_003315D8(hst);
            if (ret == 0) {
                if (err == 1) {
                    hst->stat = 9;
                } else {
                    hst->stat = 3;
                }
                D_003D846C++;
            }
        }
    }
}
