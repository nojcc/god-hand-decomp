/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_001712C8: 306 for 309 instructions. Retail sets the mesh pointer inside the first
 * loop and keeps it at sp + 0x80 (0x17138C, 0x171398); this build sets it once before the
 * loop. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModelFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* File-local views. The object sets up a 4 x 6 mesh at 0x1AE0 (00171070.c:22), so 5 x 7
 * nodes; a node's position is at 0 and nodes are 0x50 apart (0x1714BC..0x1714D8). */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    char unk10[0x40];
} SpringNode;

typedef struct SpringMesh {
    int cols;                           /* 0x00 (0x17149C) */
    int rows;                           /* 0x04 */
    char unk08[0x8];
    SpringNode *nodes;                  /* 0x10 (0x1714B0) */
} SpringMesh;

typedef struct LimbChainObj {
    cOmBase base;
    char unk5E0[0x1AE0 - 0x5E0];
    SpringMesh mesh;                    /* 0x1AE0 */
} LimbChainObj;

/* Node (col, row). A helper, not the index at each use: retail reads nodes in the first loop
 * through a copy of &mesh it keeps in s6 (0x1712F4, 0x1713B4); nodes[i] there gives 295 for
 * 309 instructions. */
static __inline__ cVec *SpringMesh_at(SpringMesh *m, int col, int row)
{
    return &m->nodes[row * (m->cols + 1) + col].pos;
}

/* No header declares these; the types follow their definitions (00150138.c:258,
 * 002ad590.c:14, 001717c0.c:13, 0013c930.c:13, 0015a878.c:10), and func_001501D0 takes a
 * part and the object's flags (0x17139C..0x1713A4). BuildMatrixAndForward_147BB0's
 * definition takes ints (00147bb0.c:6); all three carry matrix and quaternion pointers. */
extern unsigned char D_003BDA00;
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(cParts *part, int flags);
extern void func_002AD590(void *arg, float f12);
extern void func_001717C0(char *self, float *p1, float *p2);
extern void MtxInitTransVec(float *a0, float *a1);
extern void Quaternion_SetVectorRotation(float *q, float *a, float *b);
extern void BuildMatrixAndForward_147BB0(float *dst, float *src, float *q);

/* Chain i (0..4) starts at part D_004209E8[i]; a part out of range is 0 (0x171358..0x171388).
 * First, each chain's first part is updated (cParts_calcLocal, func_001501D0) and its world
 * position, w = 1, goes to node (i, 0) (0x171348..0x1713F0). The mesh is stepped by 1/30
 * (0x1713F8..0x171408). When D_003BDA00 is set it is cleared and func_001717C0 gets the
 * object, its position and rotation (0x17140C..0x171428); otherwise nothing. Then for parts
 * j = 0..6 of each chain (0x171448..0x1716E0): r = Quaternion_SetVectorRotation of (0, -1, 0)
 * and unit(node (i, j + 1) - node (i, j)), zero when that length is not above 0 (0x171530);
 * q = the parent's world rotation (func_0015A190, mtx.h:22), inverted (0x171590..0x1715F4);
 * the local matrix is set to the anchor translation (MtxInitTransVec, 0013c930.c:13-30) and
 * passed to BuildMatrixAndForward_147BB0 with q * r (0x1715F8..0x1716B8), then
 * func_001501D0 runs. Last, part D_004209E8[i] + 6 of each chain gets its anchor
 * translation alone (0x1716F8..0x171760). */
__attribute__((section(".text.func_001712C8")))
void func_001712C8(LimbChainObj *self)
{
    int i;
    int j;
    /* One pointer for the step and the second loop's node reads: 297 for 309 instructions
     * with &self->mesh at each. */
    SpringMesh *m;
    /* down is kept: retail keeps -1.0 in f21 across the second loop (0x17142C, 0x17150C);
     * 303 for 309 instructions with the constant written in place. */
    float down;

    /* cOmBase begins with the cModel fields (cOmBase.h:37, cGameObj.h:100, cObjBase.h:102,
     * cObj.h:33). */
    cModel_calcNullPart((cModel *)self);
    m = &self->mesh;
    for (i = 0; i < 5; i++) {
        int frame[3];
        cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_004209E8[i]);

        cVec p;

        /* The children are typed cOmBase (cModel.h:280) and begin with the cParts fields. */
        cParts_calcLocal((cParts *)part);
        func_001501D0((cParts *)part, self->base.objFlags);
        CVEC_INIT_XYZ(p, part->mtx[12], part->mtx[13], part->mtx[14]);
        CVEC_PUT(SpringMesh_at(&self->mesh, i, 0), p);
    }
    func_002AD590(m, 0.033333335f);
    if (D_003BDA00 != 0) {
        D_003BDA00 = 0;
        /* func_001717C0's definition takes char * (001717c0.c:13). */
        func_001717C0((char *)self, &self->base.pos->x, &self->base.rot.x);
    }
    /* next is kept: retail keeps i + 1 at sp + 0x70 and reloads i from it
     * (0x171448..0x171450, 0x1716D8); 301 for 309 instructions without it. */
    down = -1.0f;
    i = 0;
    while (i < 5) {
        int next = i + 1;
        int first = D_004209E8[i];

        for (j = 0; j < 7; j++) {
            cOmBase *part;
            /* In a block, so its slot at sp + 0 is free for the copy of dir (0x171474,
             * 0x1714EC). */
            {
                int frame[3];

                part = cOmBase_childAtIdx(&self->base, frame, first + j);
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

                CVEC_INIT_XYZ(up, 0.0f, down, 0.0f);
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
            /* qp is kept: retail reads q.y, q.z and q.w back through the pointer in s5
             * (0x171618..0x171624); 299 for 309 instructions with q's fields. All four products
             * come before any store, as in retail; written into t field by field, each store
             * to t reloads q through qp. */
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
            /* By field: retail stores each product to r and t (0x171684..0x1716A0); r = t
             * copies with ldl/sdl pairs. */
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
    for (i = 0; i < 5; i++) {
        int frame[3];
        cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_004209E8[i] + 6);

        MtxInitTransVec(part->mtxLocal, &part->anchor->x);
        func_001501D0((cParts *)part, self->base.objFlags);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001712C8);
#endif

}
