/* cygnus-2.96 matched TU. */

extern void func_0036E200(void *a0);
extern void calcHvSize(int *s);
extern void func_0036E378(void *a0);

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

typedef struct MpvSeqHdr {
    unsigned int startCode;     /* 0x00 */
    unsigned int width;         /* 0x04 */
    unsigned int height;        /* 0x08 */
    unsigned int aspect;        /* 0x0C */
    unsigned int frameRate;     /* 0x10 */
    unsigned int bitRate;       /* 0x14 */
    unsigned int markerBit;     /* 0x18 */
    unsigned int vbvBufSize;    /* 0x1C */
    unsigned int constrained;   /* 0x20 */
    unsigned int loadIntraQ;    /* 0x24 */
    unsigned int loadNonIntraQ; /* 0x28 */
    int pad2C[166];
    int unk2C4;                 /* 0x2C4 */
    int unk2C8;                 /* 0x2C8 */
    int pad2CC[15];
    int unk308;                 /* 0x308 */
    int unk30C;                 /* 0x30C */
    int pad310[68];
    int hdrType;                /* 0x420 */
    int pad424[2];
    int shcCnt;                 /* 0x42C */
    int pad430[25];
    int errCnt;                 /* 0x494 */
    int pad498[3];
    int unk4A4;                 /* 0x4A4 */
    int unk4A8;                 /* 0x4A8 */
    int unk4AC;                 /* 0x4AC */
} MpvSeqHdr;

/* Parses an MPEG-1 sequence_header into decoder state at ctx + 0x160, counts
 * sequence/dimension/aspect/frame-rate errors, and returns the byte past the header. */
__attribute__((section(".text.parseShc")))
char *parseShc(char *ctx, char *start)
{
    MpvSeqHdr *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;
    int i;

    d = (MpvSeqHdr *)(ctx + 0x160);
    d->hdrType = 1;
    d->shcCnt = d->shcCnt + 1;
    d->unk4A4 = 0;
    d->unk4A8 = 0;
    d->unk4AC = 0;
    state = d->unk308;
    if ((state != 0 && state != 0x40) || d->unk30C != 0) {
        d->errCnt = d->errCnt + 1;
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

    GETBITS(12, d->width);
    GETBITS(12, d->height);
    GETBITS(4, d->aspect);
    GETBITS(4, d->frameRate);
    GETBITS(18, d->bitRate);
    GETBITS(1, d->markerBit);
    GETBITS(10, d->vbvBufSize);
    GETBITS(1, d->constrained);
    GETBITS(1, d->loadIntraQ);
    if (d->loadIntraQ != 0) {
        for (i = 0; i < 64; i++) {
            SKIPBITS(8);
        }
    }
    GETBITS(1, d->loadNonIntraQ);
    {
        /* Pre-loaded countdown counter keeps retail's bgez/addiu loop shape. */
        int j = 63;
        if (d->loadNonIntraQ != 0) {
            do {
                SKIPBITS(8);
            } while (--j >= 0);
        }
    }

    calcHvSize((int *)d);
    func_0036E378(d);

    if (d->unk2C4 == 0) {
        d->errCnt = d->errCnt + 1;
    }
    if (d->unk2C8 == 0) {
        d->errCnt = d->errCnt + 1;
    }
    if (d->aspect - 1 >= 4) {
        d->errCnt = d->errCnt + 1;
    }
    if (d->frameRate - 1 >= 8) {
        d->errCnt = d->errCnt + 1;
    }

    {
        int nb = bitpos + (p - start) * 8;
        d->unk308 = 0x10;
        d->unk30C = 1;
        return start + (nb - 57) / 8;
    }
}
