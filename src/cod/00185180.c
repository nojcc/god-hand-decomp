/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl40.h"

extern void func_001851C0(void *, unsigned int);

/* Once every part is dead (cOl40_stepIdle's else branch): break the whole
 * object (func_001851C0 with 4) the first time, then mark it dead. */
__attribute__((section(".text.func_00185180")))
void func_00185180(cOl40 *self)
{
    if (self->dead[0] != 0)
        return;
    func_001851C0(self, 4);
    self->dead[0] = 1;
}
