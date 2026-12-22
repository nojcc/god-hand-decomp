/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_001A8B38: the frame (0x130) and the vector slots are retail's; this build is 415
 * words to retail's 430. Retail keeps -1.0f in f21 for the whole part loop (0x1A8E34) and
 * spills &u, &D_00427948[i / 2], i + 1 and i % 2 to sp+0x70..0x7C (0x1A8E3C..0x1A8E74);
 * this build loads -1.0f in the loop and keeps those in registers. Retail stores the
 * product to r before the copy (0x1A90C0..0x1A90DC); this build stores the copy first. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/ptrVec.h"
#include "godhand/globals.h"

/* No header declares these. The types are the definitions' where one exists (00150138.c:258,
 * 0013c930.c:13, 0015a878.c:10, 002adf50.c:18, 002ad590.c:14, 002ae1c8.c:4); func_002ADC70,
 * func_001501D0, BuildMatrixAndForward_147BB0 and func_001A9210 have none on main, and follow
 * the calls at 0x1A8D3C, 0x1A8C04, 0x1A90F0 and 0x1A8E28. */
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(void *part, int objFlags);
extern void MtxInitTransVec(float *a0, float *a1);
extern void BuildMatrixAndForward_147BB0(void *a0, void *a1, void *a2);
extern void Quaternion_SetVectorRotation(float *q, float *a, float *b);
extern void func_002ADC70(void *self, cVec *center, float radius, float height);
extern void func_002ADF50(char *self, void *a1, float a2);
extern void func_002AD590(void *arg, float f12);
extern void func_002AE1C8(char *obj);
extern void func_001A9210(void *self, cVec *pos, cVec *rot);
extern unsigned char D_003BDC00;

/* The node grid at 0xE40 of this class (vtable D_00427A58, 001a88b0.c:15), which no header
 * describes: nodes are 0x50 apart (0x1A8EEC; the constructor steps 0x50 per node,
 * 001a88b0.c:18-21) and the row stride is unk00 + 1 (0x1A8ECC). */
typedef struct ClothNode {
    cVec pos;
    char unk10[0x40];
} ClothNode;

typedef struct ClothSet {
    int unk00;
    char unk04[0xC];
    ClothNode *nodes;                   /* 0x10 (0x1A8ED4) */
} ClothSet;

#define OM_CLOTH(s) ((ClothSet *)((char *)(s) + 0xE40))

/* The const int & helper, as in 00189818.cc:37; retail stores the part count to sp+0 for it
 * (0x1A8EA0). */
static __inline__ cOmBase *childAtRange(cOmBase *b, int idx, int lo)
{
    if (cOmBase_inRange(idx, lo, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* *d = a * *d, the Hamilton product (stored at 0x1A90C0..0x1A90CC). */
static __inline__ void quat_premul(cVec *d, cVec *a)
{
    float x = a->y * d->z - a->z * d->y + a->x * d->w + a->w * d->x;
    float y = a->z * d->x - a->x * d->z + a->y * d->w + a->w * d->y;
    float z = a->x * d->y - a->y * d->x + a->z * d->w + a->w * d->z;
    float w = a->w * d->w - a->x * d->x - a->y * d->y - a->z * d->z;

    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

/* Hangs a cloth from two part chains. For the chains listed at D_00427948 (every other
 * column, i = 0 and 2), the root part is updated and its world position becomes the column's
 * top node (0x1A8B98..0x1A8C54). Every object in D_00754C58 within 1.5 horizontally
 * (x * x + z * z < 2.25, 0x1A8D10) pushes the grid: ids 0x100..0x1FE and 0x200..0x2FF as a
 * cylinder (func_002ADC70, 0x1A8D3C), ids 0x300..0x4FF other than 0x357 with half their box's
 * x half-extent (func_002ADF50, 0x1A8DD4); other ids and farther objects push nothing. The grid
 * then steps by 1/30 s (0x1A8E08), and when D_003BDC00 is set it is cleared and func_001A9210
 * runs (0x1A8E10..0x1A8E28). Each of a chain's five parts is turned from (0, -1, 0) to the
 * direction between its two nodes, relative to its parent (0x1A8E48..0x1A9100); a zero-length
 * segment leaves the direction zero (0x1A8F74).
 * Last, each chain's sixth part is reset to its anchor (0x1A9138..0x1A91B0). */
__attribute__((section(".text.func_001A8B38")))
void func_001A8B38(cOmBase *self)
{
    ClothSet *cloth = OM_CLOTH(self);
    int i;
    int j;

    /* cOmBase begins with cModel's fields (cOmBase.h:37, cGameObj.h:100, cObjBase.h:104,
     * cObj.h:33). */
    cModel_calcNullPart((struct cModel *)self);
    for (i = 0; i < 3; i++) {
        int odd = i % 2;

        if (odd == 0) {
            cOmBase *p = childAtRange(self, D_00427948[i / 2], 0);
            cVec v;

            /* The children are typed cOmBase (cModel.h:280); each begins with cParts'
             * fields (CPARTS_FIELDS, cModel.h:268). */
            cParts_calcLocal((cParts *)p);
            func_001501D0(p, self->objFlags);
            CVEC_INIT_XYZ(v, p->mtx[12], p->mtx[13], p->mtx[14]);
            CVEC_PUT(&cloth->nodes[i].pos, v);
        }
    }
    {
        cGameObj **it;

        /* PtrVec holds void * (ptrVec.h:14-15); this list holds game objects (cMc.h:42). */
        for (it = (cGameObj **)D_00754C58.v->begin; it < (cGameObj **)D_00754C58.v->end;
             it++) {
            if ((cGameObj_idInRange(*it, 0x200, 0x300) & 0xFF)
                || (cGameObj_idInRange(*it, 0x100, 0x1FF) & 0xFF)) {
                CVEC_TEMPS;

                CVEC_SUB((*it)->pos, self->pos);
                if (ret_.x * ret_.x + ret_.z * ret_.z < 2.25f) {
                    /* func_002AE1C8 takes the grid as char * (002ae1c8.c:4). */
                    func_002ADC70(cloth, (*it)->pos, 0.35f, 1.8f);
                    func_002AE1C8((char *)cloth);
                }
            } else if ((cGameObj_idInRange(*it, 0x300, 0x500) & 0xFF)
                       && (*it)->actorId != 0x357) {
                CVEC_TEMPS;

                CVEC_SUB((*it)->pos, self->pos);
                if (ret_.x * ret_.x + ret_.z * ret_.z < 2.25f) {
                    /* func_002ADF50 takes the grid as char * (002adf50.c:18). */
                    func_002ADF50((char *)cloth, (*it)->pos, (*it)->box.half[0] * 0.5f);
                    func_002AE1C8((char *)cloth);
                }
            }
        }
    }
    func_002AD590(cloth, 1.0f / 30.0f);
    if (D_003BDC00 != 0) {
        D_003BDC00 = 0;
        func_001A9210(self, self->pos, &self->rot);
    }
    for (i = 0; i < 3; i++) {
        int odd = i % 2;

        for (j = 0; j < 5; j++) {
            if (odd == 0) {
                cOmBase *p = childAtRange(self, D_00427948[i / 2] + j, 0);
                ClothNode *nodes = cloth->nodes;
                int n = cloth->unk00 + 1;
                cVec d;

                {
                    cVec t;

                    VU0_ZERO_VSUB_XYZ_MEM(&t, 0, &nodes[(j + 1) * n + i].pos,
                                          &nodes[j * n + i].pos);
                    VU0_LQC2(4, &t, 0);
                    VU0_SQC2_MEM(4, &d, 0);
                }
                cVec q;
                cVec r;
                float k;

                func_0015A190(&q.x, p->parent->mtx);
                {
                    cVec up;
                    cVec dir;
                    cVec u;
                    float len;

                    CVEC_INIT_XYZ(up, 0.0f, -1.0f, 0.0f);
                    CVEC_ZERO(u);
                    len = Tramp_001F7DF8_00101E28(&d);
                    if (len > 0.0f) {
                        float s = 1.0f / len;

                        u.w = d.w;
                        u.x = d.x * s;
                        u.y = d.y * s;
                        u.z = d.z * s;
                    }
                    CVEC_COPY(dir, &u);
                    Quaternion_SetVectorRotation(&r.x, &up.x, &dir.x);
                }
                k = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
                q.x = -q.x * k;
                q.w = q.w * k;
                q.y = -q.y * k;
                q.z = -q.z * k;
                quat_premul(&r, &q);
                {
                    cVec t;

                    /* Retail stores the product a second time, to sp+0x40, and never reads
                     * it (0x1A90D0..0x1A90DC). */
                    cVec_set4(&t, r.x, r.y, r.z, r.w);
                }
                MtxInitTransVec(p->mtxLocal, &p->anchor->x);
                BuildMatrixAndForward_147BB0(p, p, &r);
                func_001501D0(p, self->objFlags);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        int odd = i % 2;

        if (odd == 0) {
            cOmBase *p = childAtRange(self, D_00427948[i / 2] + 4, 0);

            MtxInitTransVec(p->mtxLocal, &p->anchor->x);
            func_001501D0(p, self->objFlags);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001A8B38);
#endif

}
