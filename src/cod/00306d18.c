/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"

typedef struct PoolNode306 {
    struct PoolNode306 *prev;   /* 0x00 */
    struct PoolNode306 *next;   /* 0x04 */
    unsigned char f08;          /* 0x08 */
    unsigned char f09;          /* 0x09 */
    short         f0A;          /* 0x0A */
    cVec         *vecs;         /* 0x0C */
    short         f10;          /* 0x10 */
    short         f12;          /* 0x12 */
    int           f14;          /* 0x14 */
} PoolNode306;

typedef struct {
    PoolNode306  nodes[32];     /* 0x0000 */
    PoolNode306 *slots[32];     /* 0x0300 */
    cVec         vecs[1000];    /* 0x0380 */
    PoolNode306  head;          /* 0x4200 */
} Pool306;

extern PoolNode306 *func_00306F88(Pool306 *self);

static __inline__ void cVec_setZero(cVec *dst)
{
    cVec tmp;

    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 1.0f;
    if (dst != &tmp) {
        dst->x = tmp.x;
        dst->y = tmp.y;
        dst->z = tmp.z;
    }
}

__attribute__((section(".text.func_00306D18")))
void func_00306D18(Pool306 *self)
{
    unsigned int i;
    PoolNode306 *p;
    PoolNode306 *node;
    PoolNode306 *head;

    for (i = 0; i < 1000; i++) {
        cVec_setZero(&self->vecs[i]);
    }
    for (i = 0; i < 32; i++) {
        p = &self->nodes[i];
        p->prev = 0;
        p->next = 0;
        p->f08 = 0;
        p->f09 = 0;
        p->f0A = 0;
        p->f10 = 0;
        p->vecs = 0;
        p->f12 = 0;
    }
    for (i = 0; i < 32; i++) {
        self->slots[i] = 0;
    }
    node = func_00306F88(self);
    node->vecs = self->vecs;
    node->f10 = 1000;
    head = &self->head;
    head->prev = 0;
    head->f08 = 0;
    head->f09 = 0;
    head->f0A = 0;
    head->f10 = 0;
    head->vecs = 0;
    head->f12 = 0;
    head->next = node;
    node->prev = head;
}
