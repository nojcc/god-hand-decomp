/* cygnus-2.96 matched TU. */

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

typedef struct {
    int pad00[6];
    int markerBit;           /* 0x18 */
    int pad1C[39];
    unsigned int startCode;  /* 0xB8 */
    unsigned int dropFrame;  /* 0xBC */
    unsigned int hours;      /* 0xC0 */
    unsigned int minutes;    /* 0xC4 */
    unsigned int seconds;    /* 0xC8 */
    unsigned int pictures;   /* 0xCC */
    unsigned int closedGop;  /* 0xD0 */
    unsigned int brokenLink; /* 0xD4 */
    int padD8[140];
    int unk308;              /* 0x308 */
    int unk30C;              /* 0x30C */
    int pad310[68];
    int hdrType;             /* 0x420 */
    int pad424[6];
    int gopCnt;              /* 0x43C */
    int pad440[21];
    int unk494;              /* 0x494 */
    int pad498[3];
    int unk4A4;              /* 0x4A4 */
    int unk4A8;              /* 0x4A8 */
    int unk4AC;              /* 0x4AC */
} MpvGopHdr;

/* Parses an MPEG-1 group_of_pictures_header (time code, closed_gop, broken_link) into decoder state at ctx + 0x160. */
__attribute__((section(".text.func_00372028")))
char *func_00372028(char *ctx, char *start)
{
    MpvGopHdr *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;

    d = (MpvGopHdr *)(ctx + 0x160);
    d->hdrType = 2;
    d->gopCnt = d->gopCnt + 1;
    d->unk4A4 = 0;
    d->unk4A8 = 0;
    d->unk4AC = 0;
    state = d->unk308;
    if ((state != 0 && state != 8) || d->unk30C != 0) {
        d->unk494 = d->unk494 + 1;
    }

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

    GETBITS(1, d->dropFrame);
    GETBITS(5, d->hours);
    GETBITS(6, d->minutes);
    GETBITS(1, d->markerBit);
    GETBITS(6, d->seconds);
    GETBITS(6, d->pictures);
    GETBITS(1, d->closedGop);
    GETBITS(1, d->brokenLink);

    return start + ((bitpos + (p - start) * 8 - 64 + 7) / 8);
}
