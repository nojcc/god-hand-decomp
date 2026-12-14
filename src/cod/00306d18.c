/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/espSys.h"

/* *dst = cVec(0, 0, 0, 1): retail's inlined operator=, with its self-check
 * against the temporary, copying xyz only. CVEC_PUT's macro form loses the
 * dst parameter and doesn't match. */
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
void func_00306D18(espMemPool *self)
{
    unsigned int i;
    espMemNode *p;
    espMemNode *node;
    espMemNode *head;

    for (i = 0; i < ESP_MEM_BLOCK_NUM; i++) {
        cVec_setZero(&self->blocks[i]);
    }
    for (i = 0; i < ESP_MEM_NODE_NUM; i++) {
        p = &self->nodes[i];
        p->prev = 0;
        p->next = 0;
        p->used = 0;
        p->unk09 = 0;
        p->unk0A = 0;
        p->size = 0;
        p->base = 0;
        p->unk12 = 0;
    }
    for (i = 0; i < ESP_MEM_NODE_NUM; i++) {
        self->slots[i] = 0;
    }
    node = func_00306F88(self);
    node->base = (char *)self->blocks; /* (char *): espMemNode.base is a byte pointer */
    node->size = ESP_MEM_BLOCK_NUM;
    head = &self->head;
    head->prev = 0;
    head->used = 0;
    head->unk09 = 0;
    head->unk0A = 0;
    head->size = 0;
    head->base = 0;
    head->unk12 = 0;
    head->next = node;
    node->prev = head;
}
