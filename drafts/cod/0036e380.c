/* cygnus-2.96, c_flags_drop -f=-freorder-blocks. */
#include "include_asm.h"

/* NON_MATCHING parseShc (cygnus-2.96): 504 words vs 502, 62 differ. Retail
 * loads the non-intra matrix loop's count, 63, into $v1 in the delay slot of
 * the beqz that tests load_non_intra_quantiser_matrix (0x36EA60); here the
 * count goes to $a0 inside the if, and the slot stays empty. Counting down
 * with `i = 64; while (i-- > 0)` keeps 502 words with 10 differing. Only a
 * count of 63 set before the if matches. */
#ifdef NON_MATCHING
#include "godhand/M2vHn.h"

#define REFILL() \
    nxt = *p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++

#define GETBITS(n, field) \
    if (bitpos >= 32 - (n)) { \
        bitpos -= 32 - (n); \
        if (bitpos != 0) { \
            acc |= nxt >> ((n) - bitpos); \
            (field) = acc >> (32 - (n)); \
            acc = nxt << bitpos; \
        } else { \
            (field) = acc >> (32 - (n)); \
            acc = nxt; \
        } \
        REFILL(); \
    } else { \
        (field) = acc >> (32 - (n)); \
        acc <<= (n); \
        bitpos += (n); \
    }

#define SKIPBITS(n) \
    bitpos += (n); \
    if (bitpos >= 32) { \
        bitpos -= 32; \
        acc = nxt << bitpos; \
        REFILL(); \
    } else { \
        acc <<= (n); \
    }

/* Parses an MPEG-1 sequence_header into decoder state at ctx + 0x160, counts
 * sequence/dimension/aspect/frame-rate errors, and returns the byte past the header. */
__attribute__((section(".text.parseShc")))
char *parseShc(char *ctx, char *start)
{
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;
    int i;

    /* ctx is the M2V handle; its callers pass it as char *. */
    d = &((M2vHandle *)ctx)->seq;
    d->lastHeader = 1;
    d->shcCount = d->shcCount + 1;
    d->unk4A4 = 0;
    d->unk4A8 = 0;
    d->unk4AC = 0;
    state = d->expectedCode;
    if ((state != 0 && state != 0x40) || d->expectedExtId != 0) {
        d->errCount = d->errCount + 1;
    }

    func_0036E200(d);

    p = (char *)((int)start & ~3);
    bitpos = ((int)start - (int)p) * 8;

    acc = *p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    acc <<= 8;
    acc |= (unsigned char)*p++;
    REFILL();

    acc <<= bitpos;
    if (bitpos != 0) {
        d->startCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->startCode = acc;
        acc = nxt;
    }
    REFILL();

    GETBITS(12, d->horizontalSizeValue);
    GETBITS(12, d->verticalSizeValue);
    GETBITS(4, d->aspectRatio);
    GETBITS(4, d->frameRateCode);
    GETBITS(18, d->bitRateValue);
    GETBITS(1, d->markerBit);
    GETBITS(10, d->vbvBufferSizeValue);
    GETBITS(1, d->constrainedParameters);
    GETBITS(1, d->loadIntraQ);
    if (d->loadIntraQ != 0) {
        for (i = 0; i < 64; i++) {
            SKIPBITS(8);
        }
    }
    GETBITS(1, d->loadNonIntraQ);
    if (d->loadNonIntraQ != 0) {
        for (i = 0; i < 64; i++) {
            SKIPBITS(8);
        }
    }

    calcHvSize((int *)d);
    func_0036E378(d);

    if (d->horizontalSize == 0) {
        d->errCount = d->errCount + 1;
    }
    if (d->verticalSize == 0) {
        d->errCount = d->errCount + 1;
    }
    if (d->aspectRatio - 1 >= 4) {
        d->errCount = d->errCount + 1;
    }
    if (d->frameRateCode - 1 >= 8) {
        d->errCount = d->errCount + 1;
    }

    {
        int nb = bitpos + (p - start) * 8;
        d->expectedCode = 0x10;
        d->expectedExtId = 1;
        return start + (nb - 57) / 8;
    }
}
#else
INCLUDE_ASM("nonmatching", parseShc);
#endif
