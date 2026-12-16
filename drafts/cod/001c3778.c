/* NON_MATCHING func_001C3778 (sn-2.95.3-136): retail reads the count at 0x60C signed (lb), where
 * cOmHitVolume.h types it unsigned char (lbu); it also keeps a second induction variable for the
 * idx >= 0 test, which the C drops. */
#include "include_asm.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cOmHitVolume.h"

#ifdef NON_MATCHING
extern void func_001B7E50(cOmBase *self, cVec *newPos);

/* The setPos slot of a hit volume: moves it to pos (func_001B7E50); unless flags0 bit 1 is set,
 * it then clears the skip bits (CPARTS_NO_LOCAL, CPARTS_NO_PARENT) of children 1 up to the
 * table count and the part count, rebuilds the parts (cModel_calcParts) and sets the bits again. */
__attribute__((section(".text.func_001C3778")))
void func_001C3778(cOmHitVolume *self, cVec *pos)
{
    int frame[4];
    int i;

    func_001B7E50(&self->base, pos);
    if ((((long)(unsigned int)self->base.flags0 >> 1) & 1) == 0) {
        for (i = 1; i < self->count && i < self->base.partNum; i++) {
            cOmBase_childAtIdx(&self->base, frame, i)->partFlags &= ~CPARTS_NO_LOCAL;
            cOmBase_childAtIdx(&self->base, frame, i)->partFlags &= ~CPARTS_NO_PARENT;
        }
        /* struct cModel *: cOmBase begins with cModel's fields */
        cModel_calcParts((struct cModel *)self);
        for (i = 1; i < self->count && i < self->base.partNum; i++) {
            cOmBase_childAtIdx(&self->base, frame, i)->partFlags |= CPARTS_NO_LOCAL;
            cOmBase_childAtIdx(&self->base, frame, i)->partFlags |= CPARTS_NO_PARENT;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001C3778);
#endif
