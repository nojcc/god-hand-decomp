/* sn-2.95.3-136 */
/* Rank the dogs that reach the finish line: each dog without bit 0 of its flags (lwu at 0x1EC598)
 * whose position z is at most D_003BE198 + 0.2 (D_003BE198 is -45.55; c.le.s at 0x1EC614) goes
 * on a list and gets bits 0 and 3 (ori 9 at 0x1EC630); a dog with no object counts as the origin
 * (0x1EC5E0). The list is bubble-sorted by |D_003BE198 - z|, smallest first (c.lt.s at 0x1EC7A4,
 * swap at 0x1EC7B8), and each empty self->rank slot takes the next listed dog (0x1EC7F8).
 * func_001EA830 calls it (0x1EAFDC). Still differs from retail in two spots: the origin copy in
 * the first loop loads and stores in another order (retail x, y, z, 0x1EC5F4..0x1EC604), and the
 * sort stores d[0] before it loads pos[1].z (retail loads first, 0x1EC794..0x1EC798). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/DogRace.h"
#include "godhand/cOm71.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

extern float D_003BE198;

/* pos = the position of dog's object, or the origin (0, 0, 0, 1) without one (001eb7b8.cc:17) */
static __inline__ void DogRaceDog_getPos(DogRaceDog *dog, cVec *pos)
{
    cVec origin;

    if (dog->obj != 0) {
        cVec_copy3(pos, dog->obj->base.pos);
    } else {
        cVec_set4(&origin, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_copy3(pos, &origin);
    }
}

__attribute__((section(".text.func_001EC540")))
void func_001EC540(DogRace *self)
{
    DogRaceDog *list[DOGRACE_DOG_NUM];
    DogRaceDog *dog;
    int n;
    int i;
    int k;
    int a;
    int b;
    int m;

    for (k = DOGRACE_DOG_NUM - 1; k >= 0; k--) {
        list[k] = 0;
    }
    n = 0;
    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        /* retail reads the word zero-extended (lwu at 0x1EC598), as DogRace_startDogs does
         * (001ebb78.c:32) */
        long flags;

        dog = &self->dog[i];
        flags = (unsigned int)dog->flags;
        if ((flags & 1) == 0) {
            cVec pos;

            CVEC_ZERO(pos);
            DogRaceDog_getPos(dog, &pos);
            if (pos.z <= D_003BE198 + 0.2f) {
                list[n++] = dog;
                dog->flags |= 9;
            }
        }
    }
    for (a = 0; a < n - 1; a++) {
        for (b = a + 1; b < n; b++) {
            if (list[a] != 0 && list[b] != 0) {
                cVec pos[2];
                float d[2];
                cVec *v = pos;
                int c = 1;

                do {
                    VU0_SQC2_VF0(v, 0);
                    v++;
                } while (--c != -1);
                DogRaceDog_getPos(list[a], &pos[0]);
                DogRaceDog_getPos(list[b], &pos[1]);
                d[0] = __builtin_fabsf(D_003BE198 - pos[0].z);
                /* A fence, as in 002f5020.cc: without it pos[1].z is loaded before d[0] is
                 * computed (retail after its abs.s, 0x1EC790). */
                do {
                } while (0);
                d[1] = __builtin_fabsf(D_003BE198 - pos[1].z);
                if (d[1] < d[0]) {
                    dog = list[a];
                    list[a] = list[b];
                    list[b] = dog;
                }
            }
        }
    }
    {
        DogRaceDog **r = self->rank;
        DogRaceDog **p = list;

        for (m = DOGRACE_DOG_NUM - 1; m >= 0; m--, r++) {
            if (*r == 0) {
                *r = *p++;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001EC540);
#endif
