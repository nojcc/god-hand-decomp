/* cygnus-2.96 matched TU. */

extern int MPS_CheckDelim(const unsigned char *p);

typedef struct MpsSysBufEnt {
    unsigned char streamId;
    unsigned char scale;
    unsigned short size;
} MpsSysBufEnt;

typedef struct MpsSysHdCbInfo {
    int rateBound;
    unsigned char audioBound;
    unsigned char fixedFlag;
    unsigned char cspsFlag;
    unsigned char sysAudioLock;
    unsigned char sysVideoLock;
    unsigned char videoBound;
    unsigned char packetRateRestriction;
    unsigned char reserved;
    int numEnt;
    MpsSysBufEnt ent[48];
} MpsSysHdCbInfo;

typedef struct MpsSysHdr {
    int headerLen;    /* 0x00 */
    int rateBound;    /* 0x04 */
    int audioBound;   /* 0x08 */
    int videoBound;   /* 0x0C */
    int fixedFlag;    /* 0x10 */
    int cspsFlag;     /* 0x14 */
    int sysAudioLock; /* 0x18 */
    int sysVideoLock; /* 0x1C */
} MpsSysHdr;

typedef struct MpsDecObj {
    char pad00[0x28];
    MpsSysHdr sysHdr; /* 0x28 */
    char pad48[0xE4 - 0x48];
    void (*cb)(void *obj, MpsSysHdCbInfo *info); /* 0xE4 */
    void *cbObj;      /* 0xE8 */
} MpsDecObj;

#define READ_BE32(dst, p) \
    (dst) = *(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++; \
    (dst) <<= 8; \
    (dst) |= (unsigned char)*(p)++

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

/* Parses an MPEG system header into obj->sysHdr, collects P-STD buffer entries, and invokes obj->cb if registered. */
__attribute__((section(".text.mpsdec_DecSysHd")))
void mpsdec_DecSysHd(MpsDecObj *obj, unsigned char *buf, int *outLen)
{
    MpsSysHdCbInfo info;
    MpsSysHdr *hdr = &obj->sysHdr;
    char *ptr = (char *)(((unsigned int)buf + 4) & -4);
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int pktRateByte;
    char *end;

    bitpos = (((int)buf - (int)ptr) + 4) << 3;
    READ_BE32(cur, ptr);
    cur <<= bitpos;
    READ_BE32(next, ptr);

    GET_BITS(hdr->headerLen, 16);
    SKIP_BITS(1);
    GET_BITS(hdr->rateBound, 22);
    SKIP_BITS(1);
    GET_BITS(hdr->audioBound, 6);
    GET_BIT1(hdr->fixedFlag);
    GET_BIT1(hdr->cspsFlag);
    GET_BIT1(hdr->sysAudioLock);
    GET_BIT1(hdr->sysVideoLock);
    SKIP_BITS(1);
    GET_BITS(hdr->videoBound, 5);
    GET_BITS(pktRateByte, 8);

    info.numEnt = 0;
    while ((int)cur < 0) {
        unsigned int sid;
        unsigned int scale;
        unsigned int sz;

        GET_BITS(sid, 8);
        SKIP_BITS(2);
        GET_BIT1(scale);
        GET_BITS(sz, 13);
        info.ent[info.numEnt].streamId = sid;
        info.ent[info.numEnt].scale = scale;
        info.ent[info.numEnt].size = sz;
        info.numEnt++;
    }

    end = ptr + ((bitpos + 7) >> 3) - 8;
    *outLen = end - (char *)buf;
    if (MPS_CheckDelim((const unsigned char *)end) == 0 && MPS_CheckDelim((const unsigned char *)(end + 1)) == 0x40000) {
        (*outLen)++;
    }
    if (obj->cb != 0) {
        info.rateBound = hdr->rateBound;
        info.audioBound = hdr->audioBound;
        info.fixedFlag = hdr->fixedFlag;
        info.cspsFlag = hdr->cspsFlag;
        info.sysAudioLock = hdr->sysAudioLock;
        info.sysVideoLock = hdr->sysVideoLock;
        info.videoBound = hdr->videoBound;
        info.packetRateRestriction = pktRateByte >> 7;
        info.reserved = pktRateByte & 0x7F;
        obj->cb(obj->cbObj, &info);
    }
}
