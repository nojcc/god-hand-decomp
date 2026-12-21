/* sn-2.95.3-136 */
/* Hide what stands between the camera and the player. Returns at once when D_00747A78 has bit
 * 0x200000 (0x307B70). Otherwise it zeroes ten segment ends (0x307BC8) and builds the segments:
 * with camera class 1 (cCamManager_isCk_CamClass, 0x307BEC) five, from the player's position
 * raised 1.2 to the eye raised 0.2, two turned by -/+0.31415927 (0x307DF4, 0x307EE4) and four
 * offset sideways; else three, from D_005CAFF0's target to its eye (0x30819C). Each segment's
 * first line test (ChkLine, 0x3085A4) sets bit 0 of every mesh of each new model it lists
 * (0x308650) and GAMEOBJ_SCR_BEHIND on objects of the four actor groups whose name it lists
 * (0x308788); the second (0x308810) sets it on actors 0x300..0x4FF with flags2 bit 2 (0x308878).
 * Last, each group object with scrFlags bit 4 whose box func_001F92C0 finds on a segment gets
 * it (0x308994). func_0030EEE8 calls it (0x30F01C). Still differs from retail in register
 * choice (retail keeps 0xF0 in s7 and 0xE0 in fp, 0x307BA4..0x307BAC), the two spill slots at
 * 0x170 and 0x17C, and the first sqrt, which retail computes straight into f20
 * (0x307C94..0x307CB0). */
#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/gameWork.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

typedef struct HitRec {
    char pad0[8];
    unsigned short id;                  /* 0x8 */
    unsigned char num;                  /* 0xA */
    unsigned char numName;              /* 0xB */
} HitRec;

typedef struct HitKeyEnt {
    int used;
    int key;
} HitKeyEnt;

extern cCollisionScroll D_005CAE50;
extern cVec D_003BD8B0;
extern int cCamManager_isCk_CamClass(void *mgr, int cls);
extern void func_00308BC0(char *a0);
extern void HideModelMgr_ClearHiddenModelList(int *list);
extern HitKeyEnt *Obj0000_Get_Field_20_Plus_A1_Shifted3_1333B8(void *db, int id);
extern int func_003089F0(int list, int key);
extern void Quaternion_SetRotationAxis(cVec *q, cVec *axis, float angle);
extern cVec *Quat_rotatePoint(cVec *dst, cVec *q, cVec *v);
extern int func_001F92C0(cBox *box, float *m, cVec *seg, int n);

/* The frame from 0x30: the segment ends, then nine work vectors; the first two double as the
 * hit-record list and the next two as the object list of the two line tests. */
typedef struct HideFrame {
    cVec seg[10];
    union {
        struct {
            cVec at;
            cVec dir;
            cVec side;
            cVec q;
            cVec up;
            cVec unit;
            cVec r1;
            cVec rot;
            cVec t;
        } v;
        struct {
            HitRec *hit[8];
            cGameObj *obj[8];
        } l;
    } u;
} HideFrame;

/* d = *s; (operator= with this bound first, then the argument, xyz only: retail compares
 * &seg[0] in s6 with pl->pos and stores .y and .z through s6, 0x307C00..0x307C1C) */
#define CVEC_ASSIGN_PP(d, s)                                    \
    {                                                           \
        cVec *d_ = &(d);                                        \
        cVec *s_ = (s);                                         \
                                                                \
        if (d_ != s_) {                                         \
            d_->x = s_->x;                                      \
            d_->y = s_->y;                                      \
            d_->z = s_->z;                                      \
        }                                                       \
    }

/* Whether o's actor id is in one of the four ranges retail tests at 0x3086B0..0x308758. */
#define HIDE_GROUPS(o)                                                                         \
    ((cGameObj_idInRange(o, 0x100, 0x1FF) & 0xFF) || (cGameObj_idInRange(o, 0x200, 0x300) & 0xFF) \
     || (cGameObj_idInRange(o, 0x300, 0x500) & 0xFF)                                            \
     || (cGameObj_idInRange(o, 0x500, 0x600) & 0xFF))

__attribute__((section(".text.func_00307B28")))
void func_00307B28(int *list)
{
    HideFrame f;
    unsigned int nHit;
    unsigned int nObj;
    cGameObj *pl;
    cVec *p;
    int i;
    int n;
    float len;
    unsigned int j;
    int k;
    HitKeyEnt *keys;
    long *names;
    void **pp;
    cGameObj *o;
    cModelNode *m;
    int found;
    int c;

    if (D_00747A78 & 0x200000)
        return;
    /* (char *): func_00308BC0 (src/cod/0012cf70.c:86) takes the list as char *. */
    func_00308BC0((char *)list);
    HideModelMgr_ClearHiddenModelList(list);
    pl = Getplayer();
    p = f.seg;
    c = 9;
    do {
        VU0_SQC2_VF0(p, 0);
        c--;
        p++;
    } while (c != -1);
    if (cCamManager_isCk_CamClass(&D_00463050, 1)) {
        CVEC_ASSIGN_PP(f.seg[0], pl->pos);
        f.seg[0].y += 1.2f;
        CVEC_COPY(f.u.v.at, &D_00463050.player.base.eye);
        f.u.v.at.y += 0.2f;
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.side, 0, &f.u.v.at, &f.seg[0]);
        CVEC_COPY(f.u.v.dir, &f.u.v.side);
        len = sqrtf(capVu0LengthSq(&f.u.v.dir));
        VU0_VSCALE_XYZ_MEM(&f.u.v.dir, 0, 1.0f / len);
        CVEC_COPY(f.u.v.up, &D_003BD8B0);
        cVec_cross(&f.u.v.q, &f.u.v.dir, &f.u.v.up);
        cVec_unitOf(&f.u.v.unit, &f.u.v.q);
        CVEC_COPY(f.u.v.side, &f.u.v.unit);
        f.seg[1].x = f.u.v.at.x;
        f.seg[1].y = f.u.v.at.y;
        f.seg[1].z = f.u.v.at.z;

        CVEC_ASSIGN(f.seg[2], &f.seg[0]);
        CVEC_COPY(f.u.v.up, &D_003BD8B0);
        Quaternion_SetRotationAxis(&f.u.v.q, &f.u.v.up, -0.31415927f);
        Quat_rotatePoint(&f.u.v.rot, &f.u.v.q, &f.u.v.dir);
        CVEC_COPY(f.u.v.t, &f.u.v.rot);
        VU0_VSCALE_XYZ_MEM(&f.u.v.t, 0, len);
        CVEC_COPY(f.u.v.r1, &f.u.v.t);
        CVEC_COPY(f.u.v.t, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.t, 0, 0.71428573f);
        CVEC_COPY(f.u.v.unit, &f.u.v.t);
        CVEC_COPY(f.u.v.t, &f.seg[0]);
        VU0_VADD_XYZ_IP(&f.u.v.t, 0, &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.t);
        f.seg[3].x = f.u.v.up.x;
        f.seg[3].y = f.u.v.up.y;
        f.seg[3].z = f.u.v.up.z;

        CVEC_ASSIGN(f.seg[4], &f.seg[0]);
        CVEC_COPY(f.u.v.up, &D_003BD8B0);
        Quaternion_SetRotationAxis(&f.u.v.q, &f.u.v.up, 0.31415927f);
        Quat_rotatePoint(&f.u.v.rot, &f.u.v.q, &f.u.v.dir);
        CVEC_COPY(f.u.v.t, &f.u.v.rot);
        VU0_VSCALE_XYZ_MEM(&f.u.v.t, 0, len);
        CVEC_COPY(f.u.v.r1, &f.u.v.t);
        CVEC_COPY(f.u.v.t, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.t, 0, 0.71428573f);
        CVEC_COPY(f.u.v.unit, &f.u.v.t);
        CVEC_COPY(f.u.v.t, &f.seg[0]);
        VU0_VADD_XYZ_IP(&f.u.v.t, 0, &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.t);
        f.seg[5].x = f.u.v.up.x;
        f.seg[5].y = f.u.v.up.y;
        f.seg[5].z = f.u.v.up.z;

        CVEC_COPY(f.u.v.rot, &f.u.v.side);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 0.35f);
        CVEC_COPY(f.u.v.r1, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 1.0f);
        CVEC_COPY(f.u.v.unit, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.seg[0]);
        VU0_VADD_XYZ_IP(&f.u.v.rot, 0, &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.rot);
        f.seg[6].x = f.u.v.up.x;
        f.seg[6].y = f.u.v.up.y;
        f.seg[6].z = f.u.v.up.z;

        CVEC_COPY(f.u.v.rot, &f.u.v.side);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 0.45f);
        CVEC_COPY(f.u.v.r1, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 1.0f);
        CVEC_COPY(f.u.v.unit, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.seg[1]);
        VU0_VADD_XYZ_IP(&f.u.v.rot, 0, &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.rot);
        f.seg[7].x = f.u.v.up.x;
        f.seg[7].y = f.u.v.up.y;
        f.seg[7].z = f.u.v.up.z;

        CVEC_COPY(f.u.v.rot, &f.u.v.side);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 0.35f);
        CVEC_COPY(f.u.v.r1, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 1.0f);
        CVEC_COPY(f.u.v.unit, &f.u.v.rot);
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.rot, 0, &f.seg[0], &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.rot);
        f.seg[8].x = f.u.v.up.x;
        f.seg[8].y = f.u.v.up.y;
        f.seg[8].z = f.u.v.up.z;

        CVEC_COPY(f.u.v.rot, &f.u.v.side);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 0.45f);
        CVEC_COPY(f.u.v.r1, &f.u.v.rot);
        CVEC_COPY(f.u.v.rot, &f.u.v.r1);
        VU0_VSCALE_XYZ_MEM(&f.u.v.rot, 0, 1.0f);
        CVEC_COPY(f.u.v.unit, &f.u.v.rot);
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.rot, 0, &f.seg[1], &f.u.v.unit);
        CVEC_COPY(f.u.v.up, &f.u.v.rot);
        n = 5;
        f.seg[9].x = f.u.v.up.x;
        f.seg[9].y = f.u.v.up.y;
        f.seg[9].z = f.u.v.up.z;
    } else {
        CVEC_ASSIGN(f.seg[0], &D_005CAFF0->target);
        CVEC_ASSIGN(f.seg[1], &D_005CAFF0->eye);
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.dir, 0, &D_005CAFF0->eye, &f.seg[0]);
        CVEC_COPY(f.u.v.at, &f.u.v.dir);
        VU0_VSCALE_XYZ_MEM(&f.u.v.at, 0, 1.0f / sqrtf(capVu0LengthSq(&f.u.v.at)));
        CVEC_COPY(f.u.v.q, &D_003BD8B0);
        cVec_cross(&f.u.v.side, &f.u.v.at, &f.u.v.q);
        cVec_unitOf(&f.u.v.up, &f.u.v.side);
        CVEC_COPY(f.u.v.dir, &f.u.v.up);
        f.u.v.at.x = f.u.v.dir.x;
        f.u.v.at.y = f.u.v.dir.y;
        f.u.v.at.z = f.u.v.dir.z;

        CVEC_COPY(f.u.v.up, &f.u.v.at);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 0.5f);
        CVEC_COPY(f.u.v.q, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.u.v.q);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 1.0f);
        CVEC_COPY(f.u.v.side, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.seg[0]);
        VU0_VADD_XYZ_IP(&f.u.v.up, 0, &f.u.v.side);
        CVEC_COPY(f.u.v.dir, &f.u.v.up);
        f.seg[2].x = f.u.v.dir.x;
        f.seg[2].y = f.u.v.dir.y;
        f.seg[2].z = f.u.v.dir.z;

        CVEC_COPY(f.u.v.up, &f.u.v.at);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 0.5f);
        CVEC_COPY(f.u.v.q, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.u.v.q);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 1.0f);
        CVEC_COPY(f.u.v.side, &f.u.v.up);
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.up, 0, &f.seg[0], &f.u.v.side);
        CVEC_COPY(f.u.v.dir, &f.u.v.up);
        f.seg[4].x = f.u.v.dir.x;
        f.seg[4].y = f.u.v.dir.y;
        f.seg[4].z = f.u.v.dir.z;

        CVEC_COPY(f.u.v.up, &f.u.v.at);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 0.5f);
        CVEC_COPY(f.u.v.q, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.u.v.q);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 1.0f);
        CVEC_COPY(f.u.v.side, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.seg[1]);
        VU0_VADD_XYZ_IP(&f.u.v.up, 0, &f.u.v.side);
        CVEC_COPY(f.u.v.dir, &f.u.v.up);
        f.seg[3].x = f.u.v.dir.x;
        f.seg[3].y = f.u.v.dir.y;
        f.seg[3].z = f.u.v.dir.z;

        CVEC_COPY(f.u.v.up, &f.u.v.at);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 0.5f);
        CVEC_COPY(f.u.v.q, &f.u.v.up);
        CVEC_COPY(f.u.v.up, &f.u.v.q);
        VU0_VSCALE_XYZ_MEM(&f.u.v.up, 0, 1.0f);
        CVEC_COPY(f.u.v.side, &f.u.v.up);
        VU0_ZERO_VSUB_XYZ_MEM(&f.u.v.up, 0, &f.seg[1], &f.u.v.side);
        CVEC_COPY(f.u.v.dir, &f.u.v.up);
        n = 3;
        f.seg[5].x = f.u.v.dir.x;
        f.seg[5].y = f.u.v.dir.y;
        f.seg[5].z = f.u.v.dir.z;
    }

    for (i = 0; i < n; i++) {
        /* (struct AK_HIT_INFO **), (int): ChkLine's parameter types (cCollisionSolid.h:257);
         * retail passes the record list and the count's stack address (0x308580..0x3085A4). */
        if (ChkLine(&f.seg[i * 2], &f.seg[i * 2 + 1], 0, 0, 7, 0,
                    (struct AK_HIT_INFO **)f.u.l.hit, 8, (int)&nHit, 0, 0, 0, 0) != 0) {
            for (j = 0; j < nHit; j++) {
                keys = Obj0000_Get_Field_20_Plus_A1_Shifted3_1333B8(&D_005CAE50,
                                                                   f.u.l.hit[j]->id);
                for (k = 0; k < f.u.l.hit[j]->num; k++) {
                    if (keys[k].used == 0) {
                        int key = keys[k].key;

                        /* (int): func_003089F0 takes the list as int (002f9dc8.c:111);
                         * (struct cModel *): the key goes to cModel_getMeshPtr (0x308638). */
                        if (key != 0 && func_003089F0((int)list, key) != 0) {
                            for (m = cModel_getMeshPtr((struct cModel *)key, 0); m != 0;
                                 m = m->next)
                                m->dispFlags |= 1;
                        }
                    }
                }
                /* (long *): the names follow the keys (sll 3 at 0x308698). */
                names = (long *)(keys + f.u.l.hit[j]->num);
                for (k = 0; k < f.u.l.hit[j]->numName; k++) {
                    for (pp = D_00754C58.v->begin; pp < D_00754C58.v->end; pp++) {
                        o = *pp;
                        found = 0;
                        if (HIDE_GROUPS(o))
                            found = 1;
                        if ((found & 0xFF) && o->name == names[k])
                            o->scrFlags |= GAMEOBJ_SCR_BEHIND;
                    }
                }
            }
        }
        /* (int): ChkLine's object-list parameters are int (cCollisionSolid.h:258). */
        if (ChkLine(&f.seg[i * 2], &f.seg[i * 2 + 1], 0, 0, 7, 0, 0, 0, 0,
                    (int)f.u.l.obj, 8, (int)&nObj, 0) != 0) {
            for (j = 0; j < nObj; j++) {
                o = f.u.l.obj[j];
                /* (cOmBase *): flags2 is cOmBase's (cOmBase.h:41); (long)(unsigned int):
                 * retail tests the bit with lwu and dsra (0x308860). */
                if (o != 0 && (cGameObj_idInRange(o, 0x300, 0x500) & 0xFF) &&
                    (((long)(unsigned int)((cOmBase *)o)->flags2 >> 2) & 1))
                    o->scrFlags |= GAMEOBJ_SCR_BEHIND;
            }
        }
    }
    for (pp = D_00754C58.v->begin; pp < D_00754C58.v->end; pp++) {
        o = *pp;
        found = 0;
        if (HIDE_GROUPS(o))
            found = 1;
        /* (long)(unsigned int): lwu and dsra (0x308964). */
        if ((found & 0xFF) && (((long)(unsigned int)o->scrFlags >> 4) & 1) &&
            func_001F92C0(&o->box, o->mtx, f.seg, n) != 0)
            o->scrFlags |= GAMEOBJ_SCR_BEHIND;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_00307B28);
#endif
