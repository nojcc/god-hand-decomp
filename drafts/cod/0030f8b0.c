/* NON_MATCHING func_0030F8B0 (sn-2.95.3-136): inline vector erase gets pos copied to $a0 early and
 * the C50/C58 memmove tails are not cross-jumped as in retail. Retail also passes 0 in $a3 to each
 * func_00312DB8 (the find's empty iterator tag), which main declares with three parameters. */
#include "godhand/cObj.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#define OBJ_F_REMOVE        0x20000000  /* objFlags: take the object out this pass */
#define OBJ_F_REMOVE_NEXT   0x40000000  /* objFlags: set OBJ_F_REMOVE on the next pass */

/* Walks the object list (vectors of object pointers). An object whose objFlags top bit is clear
 * is released. One with OBJ_F_REMOVE set is dropped from the enemy lists (actorId 0) or the
 * other side's list, deleted through vtable slot 1 and erased from the object list. Any other is
 * aged: OBJ_F_REMOVE_NEXT becomes OBJ_F_REMOVE, and otherwise OBJ_F_REMOVE_NEXT is set. */
typedef struct {
    int unk00;
    cObj **begin;                       /* 0x04 */
    cObj **end;                         /* 0x08 */
} ObjVec;

extern ObjVec *D_00754C30;
extern ObjVec *D_00754C38;
extern ObjVec *D_00754C50;
extern ObjVec *D_00754C58;
extern cObj **func_00312DB8(cObj **first, cObj **last, cObj **value);
extern void *func_003A51F4(void *d, const void *s, unsigned int n);

static inline void VecErase30F8B0(ObjVec *v, cObj **pos)
{
    cObj **next = pos + 1;

    if (next != v->end)
        func_003A51F4(pos, next, (v->end - next) * sizeof(cObj *));
    v->end--;
}

__attribute__((section(".text.func_0030F8B0")))
void func_0030F8B0(void)
{
    cObj **it;

    for (it = D_00754C30->begin; it != D_00754C30->end;) {
        cObj *e = *it;
        int flags = e->objFlags;

        if (flags < 0) {
            if (flags & OBJ_F_REMOVE) {
                cObj **p;

                if (e->actorId == 0) {
                    p = func_00312DB8(D_00754C38->begin, D_00754C38->end, it);
                    VecErase30F8B0(D_00754C38, p);
                    p = func_00312DB8(D_00754C50->begin, D_00754C50->end, it);
                    if (p < D_00754C50->end)
                        VecErase30F8B0(D_00754C50, p);
                } else {
                    p = func_00312DB8(D_00754C58->begin, D_00754C58->end, it);
                    VecErase30F8B0(D_00754C58, p);
                }
                if (*it != 0)
                    CVCALL_FN(*it, 1, void (*)(char *, int))(CVCALL_THIS(*it, 1), 3);
                VecErase30F8B0(D_00754C30, it);
            } else {
                if (flags & OBJ_F_REMOVE_NEXT)
                    e->objFlags = flags | OBJ_F_REMOVE;
                else
                    e->objFlags = flags | OBJ_F_REMOVE_NEXT;
                it++;
            }
        } else {
            ReleaseObj(e);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0030F8B0);
#endif
