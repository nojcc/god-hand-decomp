/* NON_MATCHING func_0017C028 (sn-2.95.3-136, fp_hazard_rules mtc1): 221 words as retail.
 * The frame matches retail's (0x100, locals 0x0..0x50). Loop 1 keeps its counter and &point in
 * s4/s3 where retail has s3/s4 (0x17C0B4, 0x17C0BC), and writes the point through that pointer
 * where retail stores x, y, z at 0x10(sp) (0x17C164..0x17C16C). The empty middle loop keeps n + 1
 * in v0 where retail counts n in v1 (0x17C1DC). Loop 3 hoists its constants out of both loops;
 * retail sets them on each row (0x17C1F8..0x17C218), and it keeps a second zero-divide check
 * that retail drops at 0x17C278. func_001A9210 has the same 221 instructions with other
 * constants. */
#include "include_asm.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"

#ifdef NON_MATCHING
/* One grid point: its position at 0 (0x17C180), 0x50 bytes a point (0x17C160). */
typedef struct SpringNode {
    cVec pos;                           /* 0x00 */
    char unk10[0x40];
} SpringNode;

/* The grid at cOl1c+0xD80: cols at 0 (0x17C140), the points at 0x10 (0x17C15C). */
typedef struct SpringMesh {
    int cols;                           /* 0x00 */
    int rows;                           /* 0x04 */
    char unk08[0x8];
    SpringNode *nodes;                  /* 0x10 */
} SpringMesh;

typedef struct cOl1c {
    cOmBase base;
    char unk5E0[0xD80 - 0x5E0];
    SpringMesh mesh;                    /* 0xD80 */
} cOl1c;

/* The frame: the first loop's dead part count at 0 and point at 0x10 (0x17C104, 0x17C164);
 * the third loop's sum, scaled difference, difference and work vector (0x17C2A0..0x17C2FC).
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

extern unsigned char D_00421AE0[];
extern unsigned char D_00421B20[];
extern void cModel_calcNullPart(cModel *self);
extern void cParts_calcLocal(cParts *part);
extern void func_001501D0(cParts *part, int objFlags);
extern void func_002AD2B8(SpringMesh *mesh, int nodeCount, unsigned char *nodeDefs,
                          int linkCount, unsigned char *linkDefs, int a5, float f);

/* Move to pos and rot, then rebuild the 5 x 3 grid: the even columns from the world positions
 * of the parts D_00421AD0 lists, the odd ones halfway between their neighbours, and restart
 * the springs. */
__attribute__((section(".text.func_0017C028")))
void func_0017C028(cOl1c *self, cVec *pos, cVec *rot)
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
    /* cOl1c starts with cModel's fields (cOmBase, cOmBase.h:7) */
    cModel_calcNullPart((cModel *)self);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            if (j / 2 * 2 == j) {
                cOmBase *part = cOmBase_childAtIdx(&self->base, &f.part.count,
                                                   D_00421AD0[j / 2] + i);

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
        /* One mesh pointer a row: retail copies it into s0 on each row (0x17C208). */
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
    func_002AD2B8(&self->mesh, 0x3E, D_00421AE0, 0xF, D_00421B20, 0x1E, 5.0f);
}
#else
INCLUDE_ASM("asm/nonmatching", func_0017C028);
#endif
