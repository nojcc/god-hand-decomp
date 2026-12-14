/* cygnus-2.96: func_00344568, allocates a buffer for a creator handle (own pool or user malloc) and records it. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern void *mwsfcre_OrgMalloc(MwsfdHn *c, int size);
extern void *mwsfcre_UsrMalloc(int size);
extern int mwsfcre_IncMallocCnt(MwsfdHn *c);

__attribute__((section(".text.func_00344568")))
void *func_00344568(MwsfdHn *c, int size)
{
    int *pool = &c->pool;
    void *p;

    if (c->nbuf >= MWSFD_BUF_NUM) {
        MWSFSVM_Error(D_00457748);
        return 0;
    }
    if (size < 0)
        return 0;
    if (*pool != 0)
        p = mwsfcre_OrgMalloc(c, size);
    else
        p = mwsfcre_UsrMalloc(size);
    if (p != 0) {
        c->buf[c->nbuf] = p;
        mwsfcre_IncMallocCnt(c);
    }
    return p;
}
