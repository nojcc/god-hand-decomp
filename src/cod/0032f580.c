/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"

typedef struct AixTrack {
    unsigned char f00;
    char pad01[3];
    int f04;
    char pad08[8];
} AixTrack;

typedef struct AixPhrase {
    int f00;
    int f04;
    int f08;
    int f0C;
} AixPhrase;

typedef struct AixLoop {
    short f00;
    short f02;
    short f04;
    short f06;
} AixLoop;

typedef struct AixInfoFull {
    unsigned char f00;          /* 0x0000 */
    unsigned char f01;          /* 0x0001 */
    char pad02[2];
    int f04;                    /* 0x0004 */
    float f08;                  /* 0x0008 */
    signed char nOut;           /* 0x000C */
    char pad0D[3];
    AixTrack tracks[32];        /* 0x0010 */
    int nPhrases;               /* 0x0210 */
    AixPhrase phrases[360];     /* 0x0214 */
    int nLoop;                  /* 0x1894 */
    AixLoop loops[4];           /* 0x1898 */
} AixInfoFull;

extern char D_00453010[];
extern unsigned int strlen(const char *s);
extern int func_003A50B4(const void *s1, const void *s2, unsigned int n);
extern void func_0032F938(unsigned char *a0);

#define RD_U16_BE(p) (((unsigned int)(p)[0] << 8) | (unsigned int)(p)[1])
#define RD_U32_BE(p) \
    (((unsigned int)(p)[0] << 24) | ((unsigned int)(p)[1] << 16) | \
     ((unsigned int)(p)[2] << 8) | (unsigned int)(p)[3])

/* Parses an AIX container header ('AIXF') into info. Returns -1 when len < 0x1800
 * or the footer signature does not match, 0 (after clearing info via func_0032F938)
 * when the magic is not 'AIXF', and chunkSize + 8 on success. */
__attribute__((section(".text.func_0032F580")))
int func_0032F580(unsigned char *ptr, int len, AixInfo *infoArg)
{
    AixInfoFull *info = (AixInfoFull *)infoArg;
    unsigned char *p = ptr;
    unsigned int tagLen = strlen(D_00453010);
    unsigned int chunkSize;
    int i;
    int nLoop;

    if (len < 0x1800) {
        return -1;
    }

    if (RD_U32_BE(p) != 0x41495846) {
        func_0032F938((unsigned char *)info);
        return 0;
    }
    p += 4;

    chunkSize = RD_U32_BE(p);
    p += 4;

    if (func_003A50B4(ptr + (chunkSize - tagLen) + 8, D_00453010, tagLen) != 0) {
        return -1;
    }

    info->f00 = *p++;
    info->f01 = *p++;
    info->f08 = (float)(int)RD_U16_BE(p);
    p += 2;
    {
        /* Binding hdr = p + 4 preserves retail's 8-byte / 16-byte pointer steps. */
        unsigned int v = RD_U32_BE(p);
        unsigned char *hdr = p + 4;
        info->f04 = (int)v;
        p = hdr;
        p += 8;
        info->nPhrases = (int)RD_U16_BE(p);
        p = hdr + 16;
    }

    for (i = 0; i < info->nPhrases; i++) {
        info->phrases[i].f00 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f04 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f08 = (int)RD_U32_BE(p);
        p += 4;
        info->phrases[i].f0C = (int)RD_U32_BE(p);
        p += 4;
    }

    nLoop = (signed char)*p;
    p += 8;
    info->nLoop = nLoop;
    for (i = 0; i < nLoop; i++) {
        info->loops[i].f00 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f02 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f04 = (short)RD_U16_BE(p);
        p += 2;
        info->loops[i].f06 = (short)RD_U16_BE(p);
        p += 2;
    }

    info->nOut = (signed char)*p;
    p += 8;
    for (i = 0; i < info->nOut; i++) {
        info->tracks[i].f04 = (int)RD_U32_BE(p);
        p += 4;
        info->tracks[i].f00 = *p;
        p += 4;
    }

    return (int)chunkSize + 8;
}
