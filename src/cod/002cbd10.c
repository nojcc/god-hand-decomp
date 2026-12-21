/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"

/* Walks recent[] from recentPos down (0x2CBD20, 0x2CBDB4), wrapping below 0 (0x2CBD4C).
 * An entry counts only if key is 0 or its tick is key (0x2CBD48, 0x2CBD5C) and its a is id
 * (0x2CBD70). Returns 1 when its b is code (0x2CBD84); returns 0 at the (n + 1)-th such
 * entry with b in lo..hi (0x2CBDA4), or after 16 entries (0x2CBDAC). */
__attribute__((section(".text.func_002CBD10")))
int func_002CBD10(cSnd *self, short id, short code, int key, short lo, short hi, int n)
{
    int idx = self->recentPos;
    int i = 0;
    short v;

    do {
        if (idx <= -1)
            idx += 16;
        if (key == 0 || key == self->recent[idx].tick) {
            if (id == self->recent[idx].a) {
                v = self->recent[idx].b;
                if (code == v)
                    return 1;
                if (v >= lo && hi >= v && --n == -1)
                    break;
            }
        }
        i++;
        idx--;
    } while (i < 16);
    return 0;
}
