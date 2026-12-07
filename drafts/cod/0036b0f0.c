/* cygnus-2.96, c_flags_drop -f=-freorder-blocks. */
#include "include_asm.h"

/* NON_MATCHING mpvhdec_DecPscSj (cygnus-2.96): 378 words, 1 differs. Retail
 * steps over the start code with a conditional move whose test is
 * `xori $v1, $a1, 0` (0x36B18C); `bitpos > 0` gives `slt $v1, $zero, $a1`
 * there, and `bitpos != 0` lets the compiler fold the step to one sllv
 * (374 vs 378 words, 307 differ). Only reading the start code into a local
 * nothing uses keeps retail's test. picture_coding_type goes through a
 * local and is read back from picAtr, as retail does (0x36B368); reading
 * it straight into picAtr: 380 words, 270 differ. */
#ifdef NON_MATCHING
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"

typedef struct MpvMvParam {
    int fullPel;
    int rSize;
    int shift;
    int range;
} MpvMvParam;

#define READ_BE32(dst, p) \
    (dst) = *(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++

/* Steps over a whole 32-bit word: the start code. */
#define SKIP_BITS32() \
    if (bitpos > 0) { \
        cur = next << bitpos; \
    } else { \
        cur = next; \
    } \
    READ_BE32(next, ptr)

#define GET_BITS(dst, n) \
    if (bitpos >= (32 - (n))) { \
        bitpos -= (32 - (n)); \
        if (bitpos != 0) { \
            cur |= next >> ((n) - bitpos); \
            (dst) = cur >> (32 - (n)); \
            cur = next << bitpos; \
        } else { \
            (dst) = cur >> (32 - (n)); \
            cur = next; \
        } \
        READ_BE32(next, ptr); \
    } else { \
        (dst) = cur >> (32 - (n)); \
        cur <<= (n); \
        bitpos += (n); \
    }

#define GET_BIT1(dst) \
    (dst) = cur >> 31; \
    if (bitpos == 31) { \
        cur = next; \
        bitpos = 0; \
        READ_BE32(next, ptr); \
    } else { \
        bitpos++; \
        cur <<= 1; \
    }

#define SKIP_BITS(n) \
    bitpos += (n); \
    if (bitpos >= 32) { \
        bitpos -= 32; \
        cur = next << bitpos; \
        READ_BE32(next, ptr); \
    } else { \
        cur <<= (n); \
    }

/* Decodes an MPEG-1 picture start code header from sj into hn->picAtr and
 * motion-vector fields. Returns -3 if extra_bit_picture runs past the chunk,
 * or 0 after splitting the consumed bytes back to sj. */
__attribute__((section(".text.mpvhdec_DecPscSj")))
int mpvhdec_DecPscSj(MpvHandle *hn, SjObj *sj)
{
    SjChunk tail;
    SjChunk *ck;
    MpvPicAtr *atr;
    char *ptr;
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int picType;

    hn->cur = 3;
    ck = &hn->ck;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, ck);

    ptr = (char *)((int)ck->data & ~3);
    atr = &hn->picAtr;
    bitpos = ((int)ck->data - (int)ptr) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);
    SKIP_BITS32();

    GET_BITS(atr->ofs, 10);
    {
        unsigned int code;
        GET_BITS(code, 3);
        atr->picType = code;
    }
    GET_BITS(hn->c, 16);

    picType = atr->picType;
    if (picType == 1 || picType == 2) {
        *(int *)(hn->unk3F8 + 8) = 0;
        (*(int *)(hn->unk3F8 + 4))++;
        *(int *)(atr->unk5C + 0xC) = *(int *)(hn->unk3F8 + 4) << 16;
    } else {
        (*(int *)(hn->unk3F8 + 8))++;
        *(int *)(atr->unk5C + 0xC) =
            ((*(int *)(hn->unk3F8 + 4) - 1) << 16) | *(int *)(hn->unk3F8 + 8);
    }

    if (picType == 2 || picType == 3) {
        MpvMvParam *mv = (MpvMvParam *)(hn->unk2C0 + 0x30);
        int r;
        GET_BIT1(mv->fullPel);
        GET_BITS(r, 3);
        r--;
        mv->shift = 27 - r;
        mv->rSize = r;
        mv->range = 1 << r;
    }
    if (picType == 3) {
        MpvMvParam *mv = (MpvMvParam *)(hn->unk2C0 + 0x54);
        int r;
        GET_BIT1(mv->fullPel);
        GET_BITS(r, 3);
        r--;
        mv->shift = 27 - r;
        mv->rSize = r;
        mv->range = 1 << r;
    }

    *(int *)(hn->unk2C0 + 0x14) = *(int *)(hn->unk2C0 + 0x1C);

    for (;;) {
        if ((cur >> 31) == 0) {
            SKIP_BITS(1);
            break;
        }
        SKIP_BITS(9);
        {
            char *end = ptr + ((bitpos + 7) >> 3) - 8;
            if (end - (char *)hn->ck.data >= hn->ck.len) {
                return -3;
            }
        }
    }

    {
        char *end = ptr + ((bitpos + 7) >> 3) - 8;
        SJ_SplitChunk(ck, end - (char *)hn->ck.data, ck, &tail);
    }
    sj->vt->putChunk(sj, 0, ck);
    sj->vt->ungetChunk(sj, 1, &tail);
    return 0;
}
#else
INCLUDE_ASM("nonmatching", mpvhdec_DecPscSj);
#endif
