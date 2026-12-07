#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct SifReq {
    char unk00[0xC];
    int state;                  /* 0x0C */
    int result;                 /* 0x10 */
    int simple;                 /* 0x14 */
    int a;                      /* 0x18 */
    int b;                      /* 0x1C */
    int c;                      /* 0x20 */
    int d;                      /* 0x24 */
    char buf28[4];              /* 0x28 */
    char buf2C[4];              /* 0x2C */
    short e;                    /* 0x30 */
    short f;                    /* 0x32 */
    char buf34[2];              /* 0x34 */
    short g;                    /* 0x36 */
    short h;                    /* 0x38 */
} SifReq;

extern int ADX_DecodeMono4(int a, int b, int c, void *p, short e, short f, void *q, short g,
                           short h);
extern int ADX_DecodeSte4(int a, int b, int c, void *p, int d, void *p2, short e, short f, void *q,
                         short g, short h);
extern void Obj33F8_SetFlag_D003EB850_FB68(void);

void ADXPD_ExecHndl(SifReq *r)
{
    if (r->state == 1)
        r->state = 2;
    if (r->state == 2) {
        if (r->simple == 1) {
            r->result =
                ADX_DecodeMono4(r->a, r->b, r->c, r->buf28, r->e, r->f, r->buf34, r->g, r->h);
        } else {
            r->result = ADX_DecodeSte4(r->a, r->b, r->c, r->buf28, r->d, r->buf2C, r->e, r->f,
                                      r->buf34, r->g, r->h);
            if (r->result % 2 == 1)
                Obj33F8_SetFlag_D003EB850_FB68();
        }
        r->state = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", ADXPD_ExecHndl);
#endif
