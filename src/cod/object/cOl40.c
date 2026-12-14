/* TU: cOl40 [object] - recovered C++ class. */
#include "include_asm.h"
#include "godhand/cOl40.h"

__attribute__((section(".text.cOl40_isDead")))
unsigned char cOl40_isDead(cOl40 *self) {
    return self->dead[0];
}
