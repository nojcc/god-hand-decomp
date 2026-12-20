/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_00182AE0: 313 for 317 instructions. The twin of func_001712C8 (drafts/cod/001712c8.cc)
 * with the same open differences: retail sets the mesh pointer inside the first loop and
 * keeps it at sp + 0x80 (0x182B9C, 0x182BA8), forms D_00422A10's address on each pass of that
 * loop (0x182B50..0x182B58) and keeps -1.0 in f21 across the second (0x182C3C, 0x182D20);
 * this build sets the pointer once before the loop, holds the address in s8 and loads -1.0
 * on each pass. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModelFn.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

/* File-local views. cOl30_SetInitialPosition fills node (col, row) of the mesh at 0xB10 at
 * (cols * row + row + col) * 0x50 (00182ff8.c:46-53); the position is at 0. */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    char unk10[0x40];
} SpringNode;

typedef struct SpringMesh {
    int cols;                           /* 0x00 (0x182CB0) */
    int rows;                           /* 0x04 */
    char unk08[0x8];
    SpringNode *nodes;                  /* 0x10 (0x182CC4) */
} SpringMesh;

typedef struct LimbChainObj {
    cOmBase base;
    char unk5E0[0xB10 - 0x5E0];
    SpringMesh mesh;                    /* 0xB10 */
} LimbChainObj;

/* Node (col, row). A helper, not the index at each use: retail reads nodes in the first loop
 * through a copy of &mesh it keeps in fp (0x182B14, 0x182BC4); nodes[i] there gives 303 for
 * 317 instructions. */
static __inline__ cVec *SpringMesh_at(SpringMesh *m, int col, int row)
{
    return &m->nodes[row * (m->cols + 1) + col].pos;
}

/* No header declares these; the types follow their definitions (00150138.c:258,
 * 002ad590.c:14, 00182ff8.c:29, 0013c930.c:13, 0015a878.c:10, 0015a040.c:151), and
 * func_001501D0 takes a part and the object's flags (0x182BAC..0x182BB4).
 * BuildMatrixAndForward_147BB0's definition takes ints (00147bb0.c:6); all three carry matrix
 * and quaternion pointers. D_003BD8B0 is (0, 1, 0, 1) (asm/data/cod/2BBF80.data.s:2298). */
extern unsigned char D_003BDB30;
extern cVec D_003BD8B0;
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(cParts *part, int flags);
extern void func_002AD590(void *arg, float f12);
extern int cOl30_SetInitialPosition(char *p, float *a1, float *a2);
extern void MtxInitTransVec(float *a0, float *a1);
extern void Quaternion_SetVectorRotation(float *q, float *a, float *b);
extern void Quaternion_AddRotationAxis(cVec *q, cVec *axis, float angle);
extern void BuildMatrixAndForward_147BB0(float *dst, float *src, float *q);

/* Chain i (0..6) starts at part D_00422A10[i]; a part out of range is 0 (0x182B68..0x182B98).
 * First, each chain's first part is updated (cParts_calcLocal, func_001501D0) and its world
 * position, w = 1, goes to node (i, 0) (0x182B50..0x182C04). The mesh is stepped by 1/30
 * (0x182C08..0x182C18). When D_003BDB30 is set it is cleared and cOl30_SetInitialPosition gets
 * the object, its position and rotation (0x182C1C..0x182C38); otherwise nothing. Then for
 * parts j = 0..1 of each chain (0x182C58..0x182F18): r = Quaternion_SetVectorRotation of
 * (0, -1, 0) and unit(node (i, j + 1) - node (i, j)), zero when that length is not above 0
 * (0x182D44), turned by rot.y about D_003BD8B0 (Quaternion_AddRotationAxis,
 * 0x182DA4..0x182DBC); q = the parent's world rotation (func_0015A190, mtx.h:22), inverted
 * (0x182DC4..0x182E28); the local matrix is set to the anchor translation (MtxInitTransVec,
 * 0013c930.c:13-30) and passed to BuildMatrixAndForward_147BB0 with q * r
 * (0x182E2C..0x182EEC), then func_001501D0 runs. Last, part D_00422A10[i] + 1 of each chain
 * gets its anchor translation alone (0x182F1C..0x182F98). */
__attribute__((section(".text.func_00182AE0")))
void func_00182AE0(LimbChainObj *self)
{
    int i;
    int j;
    /* One pointer for the step and the second loop's node reads: 307 for 317 instructions
     * with &self->mesh at each. */
    SpringMesh *m;

    /* cOmBase begins with the cModel fields (cOmBase.h:37, cGameObj.h:100, cObjBase.h:102,
     * cObj.h:33). */
    cModel_calcNullPart((cModel *)self);
    m = &self->mesh;
    for (i = 0; i < 7; i++) {
        int frame[3];
        cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_00422A10[i]);

        cVec p;

        /* The children are typed cOmBase (cModel.h:280) and begin with the cParts fields. */
        cParts_calcLocal((cParts *)part);
        func_001501D0((cParts *)part, self->base.objFlags);
        CVEC_INIT_XYZ(p, part->mtx[12], part->mtx[13], part->mtx[14]);
        CVEC_PUT(SpringMesh_at(&self->mesh, i, 0), p);
    }
    func_002AD590(m, 0.033333335f);
    if (D_003BDB30 != 0) {
        D_003BDB30 = 0;
        /* cOl30_SetInitialPosition's definition takes char * (00182ff8.c:29). */
        cOl30_SetInitialPosition((char *)self, &self->base.pos->x, &self->base.rot.x);
    }
    /* next is kept: retail keeps i + 1 at sp + 0x74 and reloads i from it
     * (0x182C58..0x182C60, 0x182F0C); 311 for 317 instructions without it. */
    i = 0;
    while (i < 7) {
        int next = i + 1;
        int first = D_00422A10[i];

        for (j = 0; j < 2; j++) {
            cOmBase *part;
            /* In a block, so its slot at sp + 0 is free for the copy of dir (0x182C88,
             * 0x182D00). */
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

                CVEC_INIT_XYZ(up, 0.0f, -1.0f, 0.0f);
                cVec b;
                {
                    cVec u;

                    cVec_unitOf(&u, &dir);
                    CVEC_COPY(b, &u);
                }
                Quaternion_SetVectorRotation(&r.x, &up.x, &b.x);
            }
            {
                cVec axis;

                CVEC_COPY(axis, &D_003BD8B0);
                Quaternion_AddRotationAxis(&r, &axis, self->base.rot.y);
            }
            float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);

            q.x = -q.x * inv;
            q.y = -q.y * inv;
            q.z = -q.z * inv;
            q.w = q.w * inv;
            /* qp is kept: retail reads q.y, q.z and q.w back through the pointer in s5
             * (0x182E4C..0x182E58); 309 for 317 instructions with q's fields. All four products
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
            /* By field: retail stores each product to r and t (0x182EB8..0x182ED4); r = t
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
    for (i = 0; i < 7; i++) {
        int frame[3];
        cOmBase *part = cOmBase_childAtIdx(&self->base, frame, D_00422A10[i] + 1);

        MtxInitTransVec(part->mtxLocal, &part->anchor->x);
        func_001501D0((cParts *)part, self->base.objFlags);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00182AE0);
#endif

}
