/* cygnus-2.96 matched TU. */

extern short D_0045A378[];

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
            (dst) = cur | (next >> (32 - bitpos)); \
            cur = next << bitpos; \
        } else { \
            (dst) = cur; \
            cur = next; \
        } \
        READ_BE32(next, ptr)

#define GET_BITS1(dst) \
        (dst) = cur >> 31; \
        if (bitpos == 31) { \
            cur = next; \
            bitpos = 0; \
            READ_BE32(next, ptr); \
        } else { \
            bitpos += 1; \
            cur <<= 1; \
        }

#define GET_BITS(dst, n) \
        if (bitpos >= 32 - (n)) { \
            bitpos -= 32 - (n); \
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
            bitpos += (n); \
            cur <<= (n); \
        }

#define GET_BITS_VAR(dst, n) \
        if (bitpos >= 32 - (n)) { \
            bitpos = (bitpos + (n)) - 32; \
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
            bitpos += (n); \
            cur <<= (n); \
        }

#define PEEK_BITS(dst, n) \
        (dst) = cur >> (32 - (n)); \
        if (bitpos > 32 - (n)) { \
            (dst) |= next >> (64 - (n) - bitpos); \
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

/* Checks whether an MPEG-1 P-picture slice contains only skipped macroblocks across mbWidth. */
__attribute__((section(".text.func_00369478")))
int func_00369478(char *buf, int bufLen, int mbWidth)
{
    char *ptr;
    int bitpos;
    unsigned int cur;
    unsigned int next;
    unsigned int val;
    int mbRem;
    int vlc;
    int len;

    ptr = (char *)((int)buf & -4);
    bitpos = (buf - ptr) << 3;
    READ_BE32(cur, ptr);
    READ_BE32(next, ptr);
    cur <<= bitpos;

    GET_BITS32(val);
    if (val != 0x101) {
        return 0;
    }

    GET_BITS(val, 5);
    GET_BITS1(val);
    if (val != 0) {
        return 0;
    }
    GET_BITS1(val);
    if (val == 0) {
        return 0;
    }

    PEEK_BITS(val, 6);
    switch (val) {
    case 0x16:
    case 0x17:
        SKIP_BITS(5);
        break;
    case 0xB:
        SKIP_BITS(6);
        break;
    default:
        return 0;
    }

    mbRem = mbWidth - 1;
    for (;;) {
        PEEK_BITS(val, 11);
        if (val == 8) {
            SKIP_BITS(11);
            mbRem -= 33;
            if (mbRem >= 34) {
                continue;
            }
        }
        break;
    }

    if ((unsigned int)(mbRem - 1) >= 33) {
        return 0;
    }

    vlc = D_0045A378[mbRem];
    len = vlc & 0xFF;
    GET_BITS_VAR(val, len);
    if ((int)val != (vlc >> 8)) {
        return 0;
    }

    PEEK_BITS(val, 6);
    switch (val) {
    case 0xB:
        SKIP_BITS(6);
        break;
    case 0x16:
    case 0x17:
        SKIP_BITS(5);
        break;
    default:
        return 0;
    }

    {
        char *end = ptr + ((bitpos + 7) >> 3) - 8;
        if (end - buf > bufLen) {
            return 0;
        }
        return 1;
    }
}
