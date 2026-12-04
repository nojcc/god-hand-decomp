/* cygnus-2.96 matched TU. */
#include "godhand/ADXStm.h"

extern void Obj3290_Tramp_0033E678_9028(void);
extern void Obj3290_Tramp_0033E690_9040(void);

/* Initialise an ADXSTM handle's source fields, sector counts and initial SJ
 * fill level inside the CRI lock pair. */
__attribute__((section(".text.ADXSTMF_SetupHandleMember")))
void ADXSTMF_SetupHandleMember(ADXStm *stm, int *fd, int ofst, int size, SjObj *sj)
{
    int nsct;
    int n;

    Obj3290_Tramp_0033E678_9028();
    stm->fd = fd;
    stm->ofst = ofst;
    stm->sj = sj;
    stm->size = size;
    stm->stat = 1;
    stm->reading = 0;
    stm->sctsize = 0x200;
    stm->limit = ADXSTM_NO_LIMIT;
    nsct = size / ADXSTM_SECTOR_SIZE;
    nsct += (size - nsct * ADXSTM_SECTOR_SIZE) > 0;
    stm->nsct = nsct;
    stm->nsct2 = nsct;
    stm->cursct = 0;
    if (sj != 0) {
        n = sj->vt->getNumData(sj, 0);
        n += sj->vt->getNumData(sj, 1);
        stm->ndata2 = n;
        stm->ndata0 = n;
        stm->ndata1 = n;
    }
    stm->used = 1;
    stm->unk44 = 0;
    Obj3290_Tramp_0033E690_9040();
}
