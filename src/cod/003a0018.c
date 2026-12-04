/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

typedef struct MpegFrameDesc {
    unsigned int addr;      /* 0x00 */
    int width;              /* 0x04 */
    int height;             /* 0x08 */
    int mb_width;           /* 0x0C */
    int mb_height;          /* 0x10 */
    char pad14[0x54];
} MpegFrameDesc; /* 0x68 */

typedef struct MpegDecState {
    char pad000[0x10C];
    unsigned int buf[3];    /* 0x10C, 0x110, 0x114 */
    char pool[0x1C];        /* 0x118 */
    int h_size;             /* 0x134 */
    int v_size;             /* 0x138 */
    int mb_width;           /* 0x13C */
    int mb_height;          /* 0x140 */
    char pad144[0x08];
    int prog_seq;           /* 0x14C */
    int chroma_fmt;         /* 0x150 */
    int matrix_coeff;       /* 0x154 */
    char pad158[0x2C];
    int pic_struct;         /* 0x184 */
    int pad188;
    int frame_pred_dct;     /* 0x18C */
    char pad190[0x08];
    int prog_frame;         /* 0x198 */
    char pad19C[0x5C];
    MpegFrameDesc frame[3]; /* 0x1F8, 0x260, 0x2C8 */
    MpegFrameDesc top[3];   /* 0x330, 0x398, 0x400 */
    MpegFrameDesc bot[3];   /* 0x468, 0x4D0, 0x538 */
    char pad5A0[0x2B8];
    int is_mpeg2;           /* 0x858 */
    char pad85C[0x20];
    int uncached_mode;      /* 0x87C */
} MpegDecState;

typedef struct sceMpegWork {
    int width;              /* 0x00 */
    int height;             /* 0x04 */
    char pad08[0x38];
    MpegDecState *dec;      /* 0x40 */
} sceMpegWork;

extern int func_0039ADD0(void *pool);
extern unsigned int func_0039ADE0(void *dec, void *pool, unsigned int size, unsigned int align);

static __inline__ void initFrame(MpegFrameDesc *f, int w, int h)
{
    f->width = w;
    f->height = h;
    f->mb_width = w >> 4;
    f->mb_height = h >> 4;
}

__attribute__((section(".text._initSeq")))
void _initSeq(void *mp_)
{
    sceMpegWork *mp = (sceMpegWork *)mp_;
    MpegDecState *dec = mp->dec;
    int w;
    int h;
    int mb_h;
    unsigned int size;

    if (!dec->is_mpeg2) {
        dec->prog_seq = 1;
        dec->chroma_fmt = 1;
        dec->prog_frame = 1;
        dec->pic_struct = 3;
        dec->frame_pred_dct = 1;
        dec->matrix_coeff = 5;
    }

    dec->mb_width = (dec->h_size + 15) >> 4;
    if (dec->is_mpeg2 && !dec->prog_seq) {
        mb_h = ((dec->v_size + 31) >> 5) << 1;
    } else {
        mb_h = (dec->v_size + 15) >> 4;
    }
    dec->mb_height = mb_h;
    h = mb_h << 4;
    w = dec->mb_width << 4;

    if (w == mp->width && h == mp->height) {
        return;
    }

    size = (unsigned int)((w * 0x180) * h) >> 8;
    mp->width = w;
    mp->height = h;
    func_0039ADD0(&dec->pool);
    dec->buf[0] = func_0039ADE0(dec, &dec->pool, size, 0x40);
    dec->buf[1] = func_0039ADE0(dec, &dec->pool, size, 0x40);
    dec->buf[2] = func_0039ADE0(dec, &dec->pool, size, 0x40);

    if (dec->uncached_mode == 0) {
        unsigned int a0 = (dec->buf[0] & 0x0FFFFFFF) | 0x20000000;
        unsigned int a1 = (dec->buf[1] & 0x0FFFFFFF) | 0x20000000;
        unsigned int a2 = (dec->buf[2] & 0x0FFFFFFF) | 0x20000000;
        int half = ((mp->width * mp->height) / 512) * 0x180;

        dec->frame[0].addr = a0;
        dec->frame[1].addr = a1;
        dec->frame[2].addr = a2;
        dec->top[0].addr = a0;
        dec->top[1].addr = a1;
        dec->top[2].addr = a2;
        dec->bot[0].addr = a0 + half;
        dec->bot[1].addr = a1 + half;
        dec->bot[2].addr = a2 + half;
    } else if (dec->uncached_mode == 1) {
        unsigned int a0 = dec->buf[0];
        unsigned int a1 = dec->buf[1];
        unsigned int a2 = dec->buf[2];
        int half = ((mp->width * mp->height) / 512) * 0x180;

        dec->frame[0].addr = a0;
        dec->frame[1].addr = a1;
        dec->frame[2].addr = a2;
        dec->top[0].addr = a0;
        dec->top[1].addr = a1;
        dec->top[2].addr = a2;
        dec->bot[0].addr = a0 + half;
        dec->bot[1].addr = a1 + half;
        dec->bot[2].addr = a2 + half;
    }

    initFrame(&dec->frame[0], w, h);
    initFrame(&dec->frame[1], w, h);
    initFrame(&dec->frame[2], w, h);
    initFrame(&dec->top[0], w, h / 2);
    initFrame(&dec->top[1], w, h / 2);
    initFrame(&dec->top[2], w, h / 2);
    initFrame(&dec->bot[0], w, h / 2);
    initFrame(&dec->bot[1], w, h / 2);
    initFrame(&dec->bot[2], w, h / 2);
}
