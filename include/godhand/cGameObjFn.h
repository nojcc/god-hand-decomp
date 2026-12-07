/* include/godhand/cGameObjFn.h - cGameObj helpers and methods more than one unit calls.
 *
 * cGameObj.h holds the record. Older units declare several of these
 * themselves with their own parameter types, so the prototypes (and the
 * state-byte helper) live here for the units that take them from a header.
 */
#ifndef GODHAND_CGAMEOBJFN_H
#define GODHAND_CGAMEOBJFN_H

#include "godhand/cGameObj.h"

/* Destructor of the cGameObj subclass with method table D_0044A660: leave
 * the damage manager and the solid-collision manager, then run
 * cGameObj__dtor. */
void func_0028EB88(struct cGameObj *self, int flags);

/* State setters: phase N at step 0, with the step argument when they take one. */
void Obj2810_SetState_1_a1(struct cGameObj *self, int arg);
void SetBytes2F4Mode1_283188(struct cGameObj *self, int arg);
void SetBytes2F4Mode11_283360(struct cGameObj *self, int arg);
void SetBytes2F4Mode10_2833C0(struct cGameObj *self, int arg);

/* Phase N at step 0, 2, 4 or 6 for kind 0 to 3 (an unknown kind gives step 0). */
void func_00281470(struct cGameObj *self, unsigned char kind);
void func_00281500(struct cGameObj *self, unsigned char kind);
void func_00281560(struct cGameObj *self, unsigned char kind);
void func_002833D8(struct cGameObj *self, unsigned char kind);
void func_00283438(struct cGameObj *self, unsigned char kind);
int func_00275888(struct cGameObj *self, float dist);
void func_002A74E0(struct cGameObj *self, cVec *pos, int flag);
unsigned char func_002A7CA0(struct cGameObj *self, cVec *out);
/* Apply the object's null-part matrix (a0+0x80) to its null speed (a0+0x330) into pos (a0+0xF0). */
void Add_nullspeed(void *a0);

/* Start effect id for self with the default parameters and kill it with self. */
void InitRenderStruct_2A8608(struct cGameObj *self, int kind, int id, int handle, int killMode,
                             void *owner);

#endif /* GODHAND_CGAMEOBJFN_H */
