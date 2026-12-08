/* include/godhand/cOmThrow.h - an object the player can pick up and throw.
 *
 * cOmThrow extends cOmBase: the first 0x5E0 bytes are the cOmBase record.
 * Its child list entry 0 is the body that SetThrow and SetFall re-aim. The
 * record's size is not known; only the fields its methods use are named.
 */
#ifndef GODHAND_COMTHROW_H
#define GODHAND_COMTHROW_H

#include "godhand/cOmBase.h"

typedef struct cOmThrow {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x610 - 0x5E0];
    cVec vel;                           /* 0x610 x, y, z: throw velocity; (0, 0.065, 0) to fall */
    char unk620[0x630 - 0x620];
    cVec bodyAnchor;                    /* 0x630 x, y, z copied to the body's anchor */
    unsigned char unk640;               /* 0x640 cleared by SetThrow */
    char unk641[3];
    int unk644;                         /* 0x644 cleared by SetThrow and SetFall */
} cOmThrow;

typedef char cOmThrow_chk_vel[((int)&((cOmThrow *)0)->vel == 0x610) ? 1 : -1];
typedef char cOmThrow_chk_644[((int)&((cOmThrow *)0)->unk644 == 0x644) ? 1 : -1];

/* Throw it with velocity v: enter phase 1, put the body back at bodyAnchor
 * with no rotation but a random 0 to 60 degree z spin. */
void cOmThrow_SetThrow(cOmThrow *self, const cVec *v);

/* Let it fall: enter phase 2 with velocity (0, 0.065, 0), and put the body
 * back at bodyAnchor with no rotation. */
void cOmThrow_SetFall(cOmThrow *self);

#endif /* GODHAND_COMTHROW_H */
