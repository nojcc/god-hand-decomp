/* cygnus-2.96 matched TU. */
#include "godhand/criSj.h"
#include "godhand/criStm.h"

typedef struct {
    void *buf;
    int   size;
} MwsfTagUsr;

typedef struct {
    int   flag;
    void *data;
    int   len;
} MwsfTagAinf;

typedef struct {
    char        pad00[0x17C];
    SjObj      *sj;         /* 0x17C */
    void       *buf;        /* 0x180 */
    int         pad184;     /* 0x184 */
    MwsfTagUsr  usr;        /* 0x188 */
    int         pad190;     /* 0x190 */
    MwsfTagAinf ainf;       /* 0x194 */
} MwsfTagWork;

extern Sint8 D_00458C98[];
extern Sint8 D_00458CA0[];
extern int MWSFTAG_ClearUsrSj(MwsfTagWork *mwsf);

__attribute__((section(".text.mwsftag_GetAinfFromSj")))
void mwsftag_GetAinfFromSj(MwsfTagWork *mwsf)
{
    SjChunk ck;
    SjChunk tag;
    SjChunk tmp;
    MwsfTagAinf *ainf;
    MwsfTagUsr *usr;
    SjObj *sj;
    int n;

    ainf = &mwsf->ainf;
    sj = mwsf->sj;
    n = sj->vt->getNumData(sj, 1);
    if (n == 0) {
        ainf->data = 0;
        ainf->len = 0;
        ainf->flag = 1;
        return;
    }
    ck.data = mwsf->buf;
    ck.len = n;
    if (SJ_SearchTag(&ck, D_00458C98, D_00458CA0, &tag) == 0) {
        ainf->data = 0;
        ainf->len = 0;
        ainf->flag = 1;
        return;
    }
    usr = &mwsf->usr;
    if (usr->buf != 0) {
        func_003A5148(usr->buf, tag.data, tag.len);
        ainf->data = usr->buf;
        ainf->len = tag.len;
        ainf->flag = 1;
        sj->vt->getChunk(sj, 1, 0x7FFFFFFF, &tmp);
        sj->vt->putChunk(sj, 0, &tmp);
        sj->vt->reset(sj);
    } else {
        ainf->data = tag.data;
        ainf->len = tag.len;
        ainf->flag = 1;
        MWSFTAG_ClearUsrSj(mwsf);
    }
}
