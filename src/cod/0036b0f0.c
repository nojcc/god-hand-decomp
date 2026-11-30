/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"

typedef struct MpvMvParam {
    int fullPel; /* 0x00 */
    int fCode;   /* 0x04 */
    int shift;   /* 0x08 */
    int range;   /* 0x0C */
} MpvMvParam;

#define READ_BE32(dst, p) \
    (dst) = *(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++

#define GET_BITS32(dst) \
    if (bitpos != 0) { \
        cur |= next >> (32 - bitpos); \
        (dst) = cur; \
        cur = next << bitpos; \
    } else { \
        (dst) = cur; \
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
    unsigned int dummy;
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
    GET_BITS32(dummy);

    GET_BITS(atr->ofs, 10);
    {
        unsigned int pt;
        GET_BITS(pt, 3);
        atr->picType = pt;
    }
    GET_BITS(hn->c, 16);

    picType = atr->picType;
    if (picType == 1 || picType == 2) {
        hn->unk400 = 0;
        hn->unk3FC++;
        atr->unk68 = hn->unk3FC << 16;
    } else {
        hn->unk400++;
        atr->unk68 = ((hn->unk3FC - 1) << 16) | hn->unk400;
    }

    /* Forward/backward MV records and quantization state live inside MpvHandle.unk2C0. */
    if (picType == 2 || picType == 3) {
        MpvMvParam *mv = (MpvMvParam *)((char *)hn + 0x2F0);
        int f;
        GET_BIT1(mv->fullPel);
        GET_BITS(f, 3);
        f--;
        mv->shift = 27 - f;
        mv->fCode = f;
        mv->range = 1 << f;
    }
    if (picType == 3) {
        MpvMvParam *mv = (MpvMvParam *)((char *)hn + 0x314);
        int f;
        GET_BIT1(mv->fullPel);
        GET_BITS(f, 3);
        f--;
        mv->shift = 27 - f;
        mv->fCode = f;
        mv->range = 1 << f;
    }

    *(int *)((char *)hn + 0x2D4) = *(int *)((char *)hn + 0x2DC);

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
