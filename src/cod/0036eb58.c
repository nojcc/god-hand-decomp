/* cygnus-2.96 matched TU. */
#include "godhand/M2vHn.h"

#define REFILL() \
    nxt = *p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++; \
    nxt <<= 8; \
    nxt |= (unsigned char)*p++

__attribute__((section(".text.func_0036EB58")))
char *func_0036EB58(char *ctx, char *start)
{
    M2vSeq *d;
    char *p;
    unsigned int acc;
    unsigned int nxt;
    int bitpos;
    int state;

    d = &((M2vHandle *)ctx)->seq;
    d->lastHeader = 1;
    d->secCount = d->secCount + 1;
    state = d->expectedCode;
    if ((state != 0 && state != 0x80) || d->expectedExtId != 0) {
        d->errCount = d->errCount + 1;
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
        d->seqEndCode = acc | (nxt >> (32 - bitpos));
        acc = nxt << bitpos;
    } else {
        d->seqEndCode = acc;
        acc = nxt;
    }
    REFILL();

    d->expectedCode = 0;
    d->expectedExtId = 0;
    return start + ((bitpos + (p - start) * 8 - 64 + 7) / 8);
}
