/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

typedef struct {
    char pad00[0x08];
    int  w;         /* 0x08 */
    int  h;         /* 0x0C */
    int  nfrm;      /* 0x10 */
    char pad14[0x10];
    int  fmt;       /* 0x24 */
} MwsfCrePrm;

extern void *D_00758A38[];
extern int mwsfcre_ConvBufFmtFromMwsfd(int fmt);
extern void *func_00344568(void *mwsf, int size);

__attribute__((section(".text.mwsfcre_MallocTab")))
int mwsfcre_MallocTab(void *mwsf, MwsfCrePrm *prm, void **tab)
{
    int w;
    int h;
    int nfrm;
    int fmt;
    int bw;
    int bh;
    int sz;
    int i;
    int ret;

    ret = 0;
    w = prm->w;
    h = prm->h;
    nfrm = prm->nfrm;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(prm->fmt);
    bw = w / 16;
    bh = h / 16;
    if (fmt == 2) {
        sz = (bw * bh) * 1024 + 64;
    } else {
        sz = (bw * bh) * 384 + 64;
    }
    if (D_003EC7D0 != 0) {
        if (D_003EC7D0 < nfrm + 2 || D_003EC7D4 < sz) {
            ret = -1;
        } else {
            for (i = 0; i < nfrm; i++) {
                tab[i] = D_00758A38[i];
                if (tab[i] == 0) {
                    ret = -1;
                }
            }
        }
    } else {
        for (i = 0; i < nfrm; i++) {
            tab[i] = func_00344568(mwsf, sz);
            if (tab[i] == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}
