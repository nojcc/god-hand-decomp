/* NON_MATCHING func_001A9210 (sn-2.95.3-136, fp_hazard_rules mtc1): 221 words as retail.
 * The same code as func_0017C028 (drafts/cod/0017c028.c) with the grid at 0xE40 (0x1A92AC),
 * the tables D_00427948, D_00427958 and D_00427998, and counts 0x4C and 0x26 (0x1A9540,
 * 0x1A954C); the same three differences remain: loop 1's counter and &point in swapped saved
 * registers, the empty middle loop's counter, and loop 3's constants hoisted out of both loops
 * with a second zero-divide check. */
#include "include_asm.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"

#ifdef NON_MATCHING
/* One grid point: its position at 0 (0x1A9368), 0x50 bytes a point (0x1A9348). */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    char unk10[0x40];
} SpringNode;

/* The grid at cOl1d+0xE40: cols at 0 (0x1A9328), the points at 0x10 (0x1A9344). */
typedef struct SpringMesh {
    int cols;                           /* 0x00 */
    int rows;                           /* 0x04 */
    char unk08[0x8];
    SpringNode *nodes;                  /* 0x10 */
} SpringMesh;

typedef struct cOl1d {
    cOmBase base;
    char unk5E0[0xE40 - 0x5E0];
    SpringMesh mesh;                    /* 0xE40 */
} cOl1d;

/* The frame: the first loop's dead part count at 0 and point at 0x10 (0x1A92EC, 0x1A934C);
 * the third loop's sum, scaled difference, difference and work vector (0x1A9488..0x1A94E4).
 * Nothing reads or writes 0x40. */
typedef union GridFrame {
    struct {
        int count;
        char unk04[0xC];
        cVec point;
    } part;
    struct {
        cVec mid;
        cVec scaled;
        cVec diff;
        cVec tmp;
        cVec unk40;
    } lerp;
} GridFrame;

extern unsigned char D_00427958[];
extern unsigned char D_00427998[];
extern void cModel_calcNullPart(cModel *self);
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(cParts *part, int objFlags);
extern void func_002AD2B8(SpringMesh *mesh, int nodeCount, unsigned char *nodeDefs,
                          int linkCount, unsigned char *linkDefs, int a5, float f);

/* Move to pos and rot, then rebuild the 5 x 3 grid: the even columns from the world positions
 * of the parts D_00427948 lists, the odd ones halfway between their neighbours, and restart
 * the springs. */
__attribute__((section(".text.func_001A9210")))
void func_001A9210(cOl1d *self, cVec *pos, cVec *rot)
{
    GridFrame f;
    int i;
    int j;
    int n;
    int m;
    int row;
    int col;

    {
        cVec *p = self->base.pos;

        if (p != pos) {
            p->x = pos->x;
            p->y = pos->y;
            p->z = pos->z;
        }
    }
    {
        cVec *e = &self->base.rot;

        if (e != rot) {
            self->base.rot.x = rot->x;
            e->y = rot->y;
            e->z = rot->z;
        }
    }
    /* cOl1d starts with cModel's fields (cOmBase, cOmBase.h:7) */
    cModel_calcNullPart((cModel *)self);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            if (j / 2 * 2 == j) {
                cOmBase *part = cOmBase_childAtIdx(&self->base, &f.part.count,
                                                   D_00427948[j / 2] + i);

                /* a child body is a cParts first (cOmBase.h:7) */
                cParts_calcLocal((cParts *)part);
                func_001501D0((cParts *)part, self->base.objFlags);
                CVEC_INIT_XYZ(f.part.point, part->mtx[12], part->mtx[13], part->mtx[14]);
                CVEC_PUT(&self->mesh.nodes[self->mesh.cols * i + i + j].pos, f.part.point);
            }
        }
    }
    for (n = 0; n < 5; n++) {
        for (m = 0; m < 3; m++) {
        }
    }
    for (row = 0; row < 5; row++) {
        /* One mesh pointer a row: retail copies it into s0 on each row (0x1A93F0). */
        SpringMesh *m = &self->mesh;

        /* One pass around the column loop: 87 differing insns without it, 79 with it
         * (match_check, fp_hazard_rules mtc1). */
        do {
            for (col = 0; col < 3; col++) {
                if (col / 2 * 2 != col) {
                    int step = 2;
                    float t = (float)(col % 2) * 0.5f;
                    int r = col % step;
                    int base = self->mesh.cols * row + row;
                    cVec *d = &m->nodes[base + col].pos;
                    cVec *a = &m->nodes[base + col - r].pos;
                    cVec *b = &m->nodes[base + col + (step - r) % step].pos;

                    VU0_ZERO_VSUB_XYZ_MEM(&f.lerp.tmp, 0, b, a);
                    VU0_LQC2(4, &f.lerp.tmp, 0);
                    VU0_SQC2_MEM(4, &f.lerp.diff, 0);
                    VU0_LQC2(4, &f.lerp.diff, 0);
                    VU0_SQC2_MEM(4, &f.lerp.tmp, 0);
                    VU0_VSCALE_XYZ_MEM(&f.lerp.tmp, 0, t);
                    VU0_LQC2(4, &f.lerp.tmp, 0);
                    VU0_SQC2_MEM(4, &f.lerp.scaled, 0);
                    VU0_LQC2(4, a, 0);
                    VU0_SQC2_MEM(4, &f.lerp.tmp, 0);
                    VU0_VADD_XYZ_IP(&f.lerp.tmp, 0, &f.lerp.scaled);
                    VU0_LQC2(4, &f.lerp.tmp, 0);
                    VU0_SQC2_MEM(4, &f.lerp.mid, 0);
                    CVEC_PUT(d, f.lerp.mid);
                }
            }
        } while (0);
    }
    func_002AD2B8(&self->mesh, 0x4C, D_00427958, 0xF, D_00427998, 0x26, 5.0f);
}
#else
INCLUDE_ASM("asm/nonmatching", func_001A9210);
#endif
