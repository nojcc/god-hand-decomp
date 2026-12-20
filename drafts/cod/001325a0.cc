/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) for the block-scoped temporaries: tmp
 * (0x10) leaves its slot when its block ends, as retail's sqc2 to 0x10 and copy to 0x0 show
 * (0x132670..0x13268C).
 * Not matching yet: 71 words differ (of 263). Retail copies the entry index to t2 and the
 * entry table to t0 for the second &entries[id] (0x132760, 0x132788) and sets the default
 * colour before the group lookup (0x13275C); this build uses both in place and sets the
 * colour in a delay slot, which reorders 0x132750..0x1327C8 and renumbers later registers.
 * Waits for cCollisionScroll.h fields: GridScroll is a local view of the offsets this body
 * reads (retail 0x1325DC..0x132758, vtx at 0x13281C); cCollisionScroll.h:41-47 names only
 * 0x0, 0x4, 0x8 and 0x14. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cCollisionScroll.h"
#include "godhand/cVec.h"
#include "godhand/drawPrim.h"
#include "godhand/vu0.h"

extern int D_00747A34;

/* One grid cell: the run of list entries for its faces (lw 0x0, lbu 0x4..0x6 at retail
 * 0x132714..0x13272C). */
typedef struct GridCell {
    unsigned int first;
    unsigned char num[3];
    char unk7;
} GridCell;

/* A ScrollEntry seen with its vertex indices (lhu 0x0..0x6 at retail 0x1327CC..0x1327E4). */
typedef struct GridFace {
    unsigned short v[4];
    char unk08[4];
    unsigned short group;
    char unk0E[2];
    unsigned int flags;
} GridFace;

typedef struct GridGroup {
    char unk0[2];
    unsigned short flags;
    char unk4[0xC];
} GridGroup;

typedef struct GridVtx {
    float x, y, z;
} GridVtx;

typedef struct GridScroll {
    ScrollData *data;
    char unk04[4];
    GridGroup *groups;
    GridVtx *vtx;
    char unk10[4];
    GridFace *faces;
    GridCell *cells;
    unsigned short *list;
    char unk20[0x10];
    cVec min;
    cVec max;
    cVec cellSize;
    char unk60[4];
    int dimA;
    int dimB;
} GridScroll;

/* Draws the collision faces of the grid cell that holds pos. Returns at once when bit
 * 0x08000000 of D_00747A34 is clear (0x1325D4), when no stage is loaded (0x1325E0), when
 * pos is outside min..max on any axis (0x1325F8..0x132664), or when the cell has no run
 * (first == -1, 0x132718). For each face, the colour comes from its group's flags: bit 2
 * gives 0x80FFFFFF (0x132780), else bit 1 gives 0x80FF0000 (0x132798), else bit 4 gives
 * 0x8000FFFF (0x1327B4), else 0x800000FF (0x13275C). A face with entry flag bit 0 clear is a
 * triangle, drawn as 4 points ending where it starts (0x1327DC, 0x132898); otherwise a quad,
 * drawn as 5 (0x13297C). */
__attribute__((section(".text.func_001325A0")))
void func_001325A0(GridScroll *self, cVec *pos)
{
    cVec d;
    GridCell *cell;
    unsigned short *p;
    unsigned int n;
    unsigned int i;
    int ix;
    int iy;
    int iz;

    if (!(D_00747A34 & 0x08000000) || self->data == 0) {
        return;
    }
    if (pos->x < self->min.x || pos->y < self->min.y || pos->z < self->min.z
        || self->max.x < pos->x || self->max.y < pos->y || self->max.z < pos->z) {
        return;
    }
    {
        cVec tmp;

        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, pos, &self->min);
        CVEC_COPY(d, &tmp);
    }
    ix = (int)(d.x / self->cellSize.x);
    iy = (int)(d.y / self->cellSize.y);
    iz = (int)(d.z / self->cellSize.z);
    cell = &self->cells[(ix * self->dimA + iy) * self->dimB + iz];
    if (cell->first == 0xFFFFFFFF) {
        return;
    }
    n = cell->num[0] + cell->num[1] + cell->num[2];
    p = &self->list[cell->first];
    for (i = 0; i < n; i++) {
        unsigned short id = *p;
        unsigned int flags = self->groups[self->faces[id].group].flags;
        unsigned int color;
        GridFace *face;
        /* Retail reads only the low byte of the entry flags here (lbu 0x1327C8); the same
         * field as unsigned int gives lw. */
        unsigned char kind;
        unsigned short i0;
        unsigned short i1;
        unsigned short i2;
        unsigned short i3;

        color = 0x800000FF;
        if (flags & 2) {
            color = 0x80FFFFFF;
        } else if (flags & 1) {
            color = 0x80FF0000;
        } else if (flags & 4) {
            color = 0x8000FFFF;
        }
        face = &self->faces[id];
        i0 = face->v[0];
        i1 = face->v[1];
        i2 = face->v[2];
        i3 = face->v[3];
        kind = face->flags;
        if (!(kind & 1)) {
            cVec line[4];
            GridVtx *b;
            GridVtx *c;

            {
                cVec *v = line;
                int k;

                for (k = 3; k != -1; k--) {
                    CVEC_ZERO(*v);
                    v++;
                }
            }
            b = &self->vtx[i1];
            c = &self->vtx[i2];
            line[0].x = self->vtx[i0].x;
            line[0].y = self->vtx[i0].y;
            line[0].z = self->vtx[i0].z;
            line[1].x = b->x;
            line[1].y = b->y;
            line[1].z = b->z;
            line[2].x = c->x;
            line[2].y = c->y;
            line[2].z = c->z;
            line[3].x = self->vtx[i0].x;
            line[3].y = self->vtx[i0].y;
            line[3].z = self->vtx[i0].z;
            Draw_Line2(line, 4, color, 1);
        } else {
            cVec line[5];
            GridVtx *a;
            GridVtx *b;
            GridVtx *c;
            GridVtx *e;

            {
                cVec *v = line;
                int k;

                for (k = 4; k != -1; k--) {
                    CVEC_ZERO(*v);
                    v++;
                }
            }
            a = &self->vtx[i0];
            b = &self->vtx[i1];
            c = &self->vtx[i2];
            e = &self->vtx[i3];
            line[0].x = a->x;
            line[0].y = a->y;
            line[0].z = a->z;
            line[1].x = b->x;
            line[1].y = b->y;
            line[1].z = b->z;
            line[2].x = c->x;
            line[2].y = c->y;
            line[2].z = c->z;
            line[3].x = e->x;
            line[3].y = e->y;
            line[3].z = e->z;
            line[4].x = a->x;
            line[4].y = a->y;
            line[4].z = a->z;
            Draw_Line2(line, 5, color, 1);
        }
        p++;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001325A0);
#endif

}
