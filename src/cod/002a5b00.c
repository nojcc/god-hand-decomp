#include "godhand/cGame.h"

/* Clear the game state, its step and the two bytes after them (store-rotation order). */

__attribute__((section(".text.func_002A5B00")))
void func_002A5B00(cGame *self)
{
    self->state = 0;
    self->step = 0;
    self->unk002 = 0;
    self->unk003 = 0;
}
