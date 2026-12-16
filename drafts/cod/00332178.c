/* NON_MATCHING func_00332178 (cygnus-2.96): retail keeps id in t0 (ours a1) and reuses t0 for the
 * used byte, and fills the dest-check beqz delay slot with the following size andi; else-if chains
 * and wrapped bodies come out further from retail. */
#include "include_asm.h"
#include "godhand/criStm.h"
#include "godhand/IopXfer.h"

#ifdef NON_MATCHING
extern char D_004541D8[];
extern char D_004541F8[];
extern char D_00454218[];
extern char D_00454230[];
extern char D_00454248[];
extern int dtx_create_rmt(int id, char *buf, unsigned int dest, int size);
extern void SyncDCache(void *start, void *end);
extern void func_003B0640(void *start, void *end);
extern void Obj0000_Increment_D_003D84B0_3320E0(int arg, char *buf, int size);
extern void dtx_def_sndcbf(int arg, char *buf, int size);

/* Opens transfer slot id on buf (size bytes, the last IOPXFER_HDR_LEN of them the uncached sequence
 * header) for IOP address dest. It reports and returns 0 when buf, dest or size is misaligned, id
 * is out of range, or the remote object can't be created; returns 0 when the slot is taken.
 * Otherwise it clears and flushes the buffer, sets the default callbacks and returns the slot. */
__attribute__((section(".text.func_00332178")))
IopXfer *func_00332178(unsigned int id, char *buf, unsigned int dest, int size)
{
    IopXfer *e;
    int rmt;
    int len;

    if ((int)buf & IOPXFER_ALIGN_BUF) {         /* alignment test on the address */
        func_003260C8(D_004541D8);
        return 0;
    }
    if (dest & IOPXFER_ALIGN_DEST) {
        func_003260C8(D_004541F8);
        return 0;
    }
    if (size & IOPXFER_ALIGN_BUF) {
        func_003260C8(D_00454218, size);
        return 0;
    }
    if (id >= IOPXFER_SLOTS) {
        func_003260C8(D_00454230, id);
        return 0;
    }
    e = &D_003D84C0[id];
    if (e->used != 0)
        return 0;
    rmt = dtx_create_rmt(id, buf, dest, size);
    e->rmt = rmt;
    if (rmt == 0) {
        func_003260C8(D_00454248);
        return 0;
    }
    len = size - IOPXFER_HDR_LEN;
    e->size = len;
    e->dsize = size;
    e->dest = dest;
    /* the header's uncached alias, an address computed from the buffer's */
    e->hdr = (IopXferHdr *)((int)(buf + len) | IOPXFER_UNCACHED);
    e->count = 0;
    e->buf = buf;
    e->state = 0;
    func_003A52F0(buf, 0, len);
    SyncDCache(e->buf, e->buf + e->size + IOPXFER_ALIGN_BUF);
    func_003B0640(e->buf, e->buf + e->size + IOPXFER_ALIGN_BUF);
    e->recv = Obj0000_Increment_D_003D84B0_3320E0;
    e->fill = dtx_def_sndcbf;
    e->used = 1;
    e->recvArg = 0;
    e->fillArg = 0;
    e->active = 1;
    return e;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00332178);
#endif
