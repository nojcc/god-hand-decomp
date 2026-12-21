/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/rand.h"
#include "godhand/seqNode.h"

/* One sound-effect table entry as SdeIssTblGet copies it out. */
typedef struct cSndSeParam {
    short bank;                 /* 0x00 */
    short idx;                  /* 0x02 */
    char unk04[5];
    unsigned char outMode;      /* 0x09 */
    char unk0A[0x16];
    unsigned char flags;        /* 0x20 bit 0x80 sets voice flag 4 */
    unsigned char randRange;    /* 0x21 */
    signed char maxPri;         /* 0x22 */
    unsigned char limit;        /* 0x23 */
    unsigned char stateHi;      /* 0x24 */
    unsigned char optLo;        /* 0x25 */
    unsigned char optHi;        /* 0x26 */
    char unk27[0x30 - 0x27];
} cSndSeParam;                  /* 0x30 */

extern int D_00747A84;

extern int cSnd_SeCheckParam(void *self, short a, short b, int c);
extern cSndSeVoice *func_002CBF78(cSnd *self, cSndSeVoice *skip, short a, short b, int mode,
                                  int maxPri);
extern float capVu0LengthAB(void *a0, void *a1);
extern int SdeSndIdNew(void);
extern void cSnd_SeRecentPush(cSnd *self, int a, int b, int tick);
extern void cSndSeVoice_Unlink(cSndSeVoice *voice);
extern void cSndSeVoice_Link(cSndSeVoice *voice);

/* Starts voice v on sound key0/key1 and returns its driver handle, or 0:
 * - key0 0 with key1 in the shared ranges moves to bank 3, key1 - 200 (0x2CE040..0x2CE09C).
 * - The entry is read by cSnd_SeCheckParam (0x2CE0BC); none gives 0. With randRange, a
 *   variant is picked by irand() and read again (0x2CE0DC, 0x2CE110).
 * - With limit and randRange, key1 steps through the variants until func_002CBD10 doesn't
 *   return 1 (0x2CE184); that one goes to cSnd_SeRecentPush (0x2CE134).
 * - With maxPri, the voice func_002CBF78 returns (0x2CE1D8) wins if its flags bit 0 is set
 *   or, at the same delay, if it is nearer the listener (capVu0LengthAB 0x2CE214,
 *   0x2CE224); otherwise it is unlinked (0x2CE23C). A win gives 0.
 * - kind from outMode: flags bit 0x20000 picks 3 or 0 (0x2CE268); otherwise by
 *   SdeSystemOutModeGet() (0x2CE288).
 * - Voice flag 4 from the entry's flags bit 0x80 (0x2CE2E8), flag 8 from D_00747A84 bit 6
 *   (0x2CE304); optFlags gains bit 0 when bit 1 or 2 is set (0x2CE350, 0x2CE368).
 * - Then the handle from SdeSndIdNew (0x2CE370) and cSndSeVoice_Link (0x2CE37C). */
__attribute__((section(".text.cSndSeVoice_Setup")))
int cSndSeVoice_Setup(cSndSeVoice *v, short key0, short key1, int flags, int delay)
{
    cSndSeParam p;
    short base;
    /* The variant n, then the n flag: as two locals, 13 words differ (of 243). */
    int n;
    int limit;
    int i;
    int hi;
    cSndSeVoice *other;
    float far;
    int opt;
    int state;

    if (key0 == 0) {
        if ((key1 >= 200 && key1 <= 232) || (key1 >= 0xEE && key1 <= 0xEF)
            || (key1 >= 0xF2 && key1 <= 0xF3) || (key1 >= 0xF8 && key1 <= 0xF9)
            || key1 == 0xEA || key1 == 0x109 || key1 == 0x10B) {
            key0 = 3;
            key1 -= 200;
        }
    }
    /* (int): the definition takes the entry's address as an int (002cf218.c:16) */
    if (cSnd_SeCheckParam(v, key0, key1, (int)&p) == -1) {
        v->handle = 0;
        return 0;
    }
    n = p.randRange;
    base = key1;
    limit = p.limit;
    if (n != 0) {
        /* unsigned: retail divides with divu (0x2CE0EC) */
        key1 += (unsigned int)irand() % (n + 1);
        if (cSnd_SeCheckParam(v, key0, key1, (int)&p) == -1) {
            v->handle = 0;
            return 0;
        }
    }
    if (limit != 0) {
        /* The fence puts base, i and hi in retail's $s5, $s0 and $s2; with a plain i = 0,
         * 9 words differ (of 243) at 0x2CE0D0 and 0x2CE150..0x2CE1B0. */
        do { i = 0; } while (0);
        if (n != 0) {
            hi = base + n;
            do {
                /* (int): both take the object as an int key (002cbd10.c:9, 002cbdc0.c:10) */
                if (func_002CBD10(&D_005FEE00, key0, key1, (int)v->obj, base, hi, limit) != 1) {
                    cSnd_SeRecentPush(&D_005FEE00, key0, key1, (int)v->obj);
                    break;
                }
                i++;
                key1++;
                if (hi < key1) {
                    key1 = base;
                }
            } while (i < n);
        }
    }
    if (p.maxPri != 0) {
        /* unsigned char: retail loads maxPri with lbu (0x2CE1C0) */
        other = func_002CBF78(&D_005FEE00, v, key0, key1, 2, (unsigned char)p.maxPri);
        n = 0;
        if (other != 0) {
            if (other->flags & 1) {
                n = 1;
            } else if (other->delay == v->delay) {
                far = capVu0LengthAB(&D_005FEE00.listenPos, other->pos);
                if (capVu0LengthAB(&D_005FEE00.listenPos, v->pos) < far) {
                    cSndSeVoice_Unlink(other);
                } else {
                    n = 1;
                }
            }
        }
        if (n == 1) {
            v->handle = 0;
            return 0;
        }
    }
    if (flags & 0x20000) {
        if (p.outMode != 0) {
            v->kind = 3;
        } else {
            v->kind = 0;
        }
    } else if (SdeSystemOutModeGet() != 0) {
        /* signed char: retail sign-extends outMode for the switch (0x2CE29C, 0x2CE2C4) */
        switch ((signed char)p.outMode) {
        case 0:
        case 1:
            v->kind = 0;
            break;
        case 2:
            break;
        case 3:
            if (v->kind != 0) {
                v->kind = 1;
            }
            break;
        }
    }
    if (p.flags & 0x80) {
        v->flags |= 4;
    }
    {
        unsigned long f = D_00747A84;
        unsigned long bit = (f >> 6) & 1;
        if (bit) {
            v->flags |= 8;
        }
    }
    state = flags | p.flags | (p.stateHi << 8);
    v->key0 = key0;
    opt = p.optLo | (p.optHi << 8);
    v->key1 = key1;
    v->stateFlags = state;
    v->optFlags = opt;
    v->delay = delay;
    if (opt & 6) {
        v->optFlags = opt | 1;
    }
    v->handle = SdeSndIdNew();
    cSndSeVoice_Link(v);
    return v->handle;
}
