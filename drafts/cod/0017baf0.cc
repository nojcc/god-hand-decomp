/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_0017BAF0: 316 for 326 instructions. Retail keeps the remainder of i / 2 at sp + 0x70
 * and tests it from there (0x17BC84..0x17BC98), keeps &u at sp + 0x78 and -1.0 in f21 across
 * the second loop (0x17BC44..0x17BC50), sets the mesh pointer in fp inside the first loop
 * (0x17BB64, 0x17BBB4) and tests the first loop's index with slti (0x17BB78); this build
 * keeps the remainder in s8, holds sp + 0x30 across the loop instead, sets the pointer once
 * and tests with bltz. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModelFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* File-local views. Node (col, row) of the mesh at 0xD80 is at (row * (cols + 1) + col)
 * * 0x50 from nodes (0x17BCE4..0x17BD14); the position is at 0. */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    char unk10[0x40];
} SpringNode;

typedef struct SpringMesh {
    int cols;                           /* 0x00 (0x17BCE4) */
    int rows;                           /* 0x04 */
    char unk08[0x8];
    SpringNode *nodes;                  /* 0x10 (0x17BCEC) */
} SpringMesh;

typedef struct LimbChainObj {
    cOmBase base;
    char unk5E0[0xD80 - 0x5E0];
    SpringMesh mesh;                    /* 0xD80 */
} LimbChainObj;

static __inline__ cVec *SpringMesh_at(SpringMesh *m, int col, int row)
{
    return &m->nodes[row * (m->cols + 1) + col].pos;
}

/* No header declares these; the types follow their definitions (00150138.c:258,
 * 002ad590.c:14, 0013c930.c:13, 0015a878.c:10), and func_001501D0 takes a part and the
 * object's flags (0x17BBB8..0x17BBC0). BuildMatrixAndForward_147BB0's definition takes ints
 * (00147bb0.c:6); all three carry matrix and quaternion pointers. func_0017C028 gets self, the
 * position pointer at 0xF0 and self + 0x100 (0x17BC30..0x17BC40). D_003BDA50 is a byte flag
 * (0x17BC28, 0x17BC34). */
extern unsigned char D_003BDA50;
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(cParts *part, int flags);
extern void func_002AD590(void *arg, float f12);
extern void func_0017C028(void *self, cVec *pos, cVec *rot);
extern void MtxInitTransVec(float *a0, float *a1);
extern void Quaternion_SetVectorRotation(float *q, float *a, float *b);
extern void BuildMatrixAndForward_147BB0(float *dst, float *src, float *q);

/* Chains i = 0..2; only even i are updated, and chain i starts at part D_00421AD0[i / 2]; a
 * part out of range is 0 (0x17BB50..0x17BBA8). First, each such chain's first part is
 * updated (cParts_calcLocal, func_001501D0) and its world position, w = 1, goes to node (i, 0)
 * (0x17BBAC..0x17BC00). The mesh is stepped by 1/30 (0x17BC14..0x17BC24). When D_003BDA50 is
 * set it is cleared and func_0017C028 gets the object, its position and rotation
 * (0x17BC28..0x17BC40); otherwise nothing. Then for parts j = 0..4 of each even chain
 * (0x17BC98..0x17BF24): r = Quaternion_SetVectorRotation of (0, -1, 0) and
 * unit(node (i, j + 1) - node (i, j)), zero when that length is not above 0 (0x17BD84); q =
 * the parent's world rotation (func_0015A190, mtx.h:22), inverted (0x17BDE4..0x17BE60); the
 * local matrix is set to the anchor translation (MtxInitTransVec, 0013c930.c:13-30) and passed
 * to BuildMatrixAndForward_147BB0 with q * r (0x17BE54..0x17BF0C), then func_001501D0 runs.
 * Last, part D_00421AD0[i / 2] + 4 of each even chain gets its anchor translation alone
 * (0x17BF48..0x17BFBC). */
__attribute__((section(".text.func_0017BAF0")))
void func_0017BAF0(LimbChainObj *self)
{
    int i;
    int j;
    SpringMesh *m;

    /* cOmBase begins with the cModel fields (cOmBase.h:37, cGameObj.h:100, cObjBase.h:102,
     * cObj.h:33). */
    cModel_calcNullPart((cModel *)self);
    m = &self->mesh;
    for (i = 0; i < 3; i++) {
        /* Not i % 2, which compiles to andi: retail subtracts twice the quotient
         * (0x17BB50..0x17BB60). */
        if (i - i / 2 * 2 == 0) {
            int frame[3];
            cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_00421AD0[i / 2]);

            cVec p;

            /* The children are typed cOmBase (cModel.h:280) and begin with the cParts fields. */
            cParts_calcLocal((cParts *)part);
            func_001501D0((cParts *)part, self->base.objFlags);
            CVEC_INIT_XYZ(p, part->mtx[12], part->mtx[13], part->mtx[14]);
            CVEC_PUT(SpringMesh_at(&self->mesh, i, 0), p);
        }
    }
    func_002AD590(m, 0.033333335f);
    if (D_003BDA50 != 0) {
        D_003BDA50 = 0;
        func_0017C028(self, self->base.pos, &self->base.rot);
    }
    /* next and odd are kept: retail keeps i + 1 at sp + 0x7C and reloads i from it
     * (0x17BC70..0x17BC78, 0x17BF2C), and tests the remainder from sp + 0x70 (0x17BC8C..0x17BC98).
     * 314 for 326 instructions without either. */
    i = 0;
    while (i < 3) {
        int next = i + 1;
        int odd = i - i / 2 * 2;

        for (j = 0; j < 5; j++) {
            cOmBase *part;

            if (odd != 0)
                continue;
            /* In a block, so its slot at sp + 0 is free for the copy of dir (0x17BCB8,
             * 0x17BD34). */
            {
                int frame[3];

                part = cOmBase_childAtIdx(&self->base, frame, D_00421AD0[i / 2] + j);
            }
            cVec dir;
            {
                cVec o;

                VU0_ZERO_VSUB_XYZ_MEM(&o, 0, SpringMesh_at(m, i, j + 1), SpringMesh_at(m, i, j));
                CVEC_COPY(dir, &o);
            }
            cVec q;

            func_0015A190(&q.x, part->parent->mtx);
            cVec r;
            {
                cVec up;

                CVEC_INIT_XYZ(up, 0.0f, -1.0f, 0.0f);
                cVec b;
                {
                    cVec u;

                    cVec_unitOf(&u, &dir);
                    CVEC_COPY(b, &u);
                }
                Quaternion_SetVectorRotation(&r.x, &up.x, &b.x);
            }
            float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);

            q.x = -q.x * inv;
            q.y = -q.y * inv;
            q.z = -q.z * inv;
            q.w = q.w * inv;
            /* qp is kept: retail reads q.y, q.z and q.w back through the pointer in s2
             * (0x17BE6C..0x17BE78); 312 for 326 instructions with q's fields. All four products
             * come before any store, as in retail (0x17BED8); written into t field by field,
             * each store to t reloads q through qp. t is kept too: retail stores the products
             * to sp + 0x40 and to r (0x17BED8..0x17BEF4); 312 for 326 instructions with r
             * only. */
            cVec t;
            cVec *qp = &q;
            float x = qp->y * r.z - qp->z * r.y + qp->x * r.w + qp->w * r.x;
            float y = qp->z * r.x - qp->x * r.z + qp->y * r.w + qp->w * r.y;
            float z = qp->x * r.y - qp->y * r.x + qp->z * r.w + qp->w * r.z;
            float w = qp->w * r.w - qp->x * r.x - qp->y * r.y - qp->z * r.z;

            t.x = x;
            t.y = y;
            t.z = z;
            t.w = w;
            r.x = t.x;
            r.y = t.y;
            r.z = t.z;
            r.w = t.w;
            MtxInitTransVec(part->mtxLocal, &part->anchor->x);
            BuildMatrixAndForward_147BB0(part->mtxLocal, part->mtxLocal, &r.x);
            func_001501D0((cParts *)part, self->base.objFlags);
        }
        i = next;
    }
    for (i = 0; i < 3; i++) {
        if (i - i / 2 * 2 == 0) {
            int frame[3];
            cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_00421AD0[i / 2] + 4);

            MtxInitTransVec(part->mtxLocal, &part->anchor->x);
            func_001501D0((cParts *)part, self->base.objFlags);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0017BAF0);
#endif

}
