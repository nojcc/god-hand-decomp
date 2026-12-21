/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv,mtc1. NON_MATCHING
 * func_002A74E0: same frame (0x140) and vector slots as retail, 493 words against 496. Retail
 * copies self, &here and the depth into s0, s8 and s6 (0x2A74FC, 0x2A7564, 0x2A7664) where this
 * build computes into them; and retail tests the node count with bgtzl (0x2A7780, 0x2A77CC,
 * 0x2A79EC) where this build branches with blez. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/cGame.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/lineGeom.h"
#include "godhand/cCollisionSolid.h"

/* The block at cGame.path (cGame.h:34), read here only: links at +4 with their count at +8
 * (0x2A79E8, 0x2A79F0), nodes at +0xC with their count at +0x10 (0x2A77C8, 0x2A77D0). A node
 * is 0x20 bytes (sll 5 at 0x2A7820) and starts with its position (copied at 0x2A77A8); a
 * link is 12 bytes (the divide by 12 at 0x2A79F8..0x2A7A08) and starts with its two node
 * numbers (lhu at 0x2A7A10 and 0x2A7A48). */
typedef struct PathNode {
    cVec pos;
    char unk10[0x10];
} PathNode;

typedef struct PathLink {
    unsigned short a;
    unsigned short b;
    char unk4[8];
} PathLink;

typedef struct PathBlock {
    char unk0[4];
    PathLink *links;
    int linkNum;
    PathNode *nodes;
    int nodeNum;
} PathBlock;

/* No header declares these. D_00747A50's type is its symbol entry's (u16) and
 * 001feaa0.c:5's; the three callees aren't decompiled, so their types follow the calls
 * (0x2A7740, 0x2A79D4, 0x2A77F0: func_0031BE88 returns the float stored at 0x2A7804). */
extern unsigned short D_00747A50;
extern PathNode *func_002A7CD0(cVec *pos, int mode);
extern PathLink *func_002A8038(cVec *pos, int mode);
extern float func_0031BE88(PathBlock *path, int *route, int max, unsigned short from, int to,
                           int depth);

/* The 16 route node numbers at 0x4D0 that func_0031BE88 fills (a1 self+0x4D0 and a2 16 at
 * 0x2A77E8..0x2A77EC); cGameObj.h:101-102 names only the first, hence the cast. */
#define ROUTE(self) ((int *)&(self)->unk4D0)

/* Each builds its result in a temporary and copies it out, as retail does (0x2A7544..0x2A7560
 * for the first addition, 0x2A75D8..0x2A75F0 for the subtraction). */
#define TRI_SUB(d, x, y)                                        \
    {                                                           \
        cVec t_;                                                \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&t_, 0, x, y);                    \
        VU0_LQC2(4, &t_, 0);                                    \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

#define TRI_ADD(d, x, y)                                        \
    {                                                           \
        cVec t_;                                                \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &t_, x);                           \
        VU0_VADD_XYZ_IP(&t_, 0, y);                             \
        VU0_LQC2(4, &t_, 0);                                    \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

static __inline__ PathNode *path_nodes(PathBlock *p)
{
    return p->nodeNum > 0 ? p->nodes : 0;
}

static __inline__ PathLink *path_links(PathBlock *p)
{
    return p->linkNum > 0 ? p->links : 0;
}

static __inline__ PathNode *path_node(PathBlock *p, int idx)
{
    if (!(cOmBase_inRange(idx, 0, p->nodeNum) & 0xFF)) {
        return 0;
    }
    return &p->nodes[idx];
}

/* Picks where self heads for on its way to pos and stores it in self->stored, with storedWait
 * and the route length in unk510. Both ends are raised by cGame.rate (lwc1 0x1AC at 0x2A7530
 * and 0x2A75A4). flag isn't read (a2 is overwritten at 0x2A74E4). The depth passed to the
 * route search is 16 under 30 units, more with distance up to 64, half again with a height gap
 * over 3.0, and scaled for D_00747A50 0x300 and 0x700 (0x2A7624..0x2A76F8).
 * - pos out of sight (ChkLine at 0x2A7730) or with no node near it (0x2A7750): head straight
 *   for it, storedWait 1 (0x2A7758).
 * - A node near self (0x2A7798): search the route. With no first node, or the first node
 *   pos's own, head straight for pos with storedWait 1 (0x2A783C); otherwise head for the
 *   first node, or skip to the third (0x2A7890..0x2A7918) or second (0x2A791C..0x2A79A4)
 *   when it is in sight (0x2A79A8).
 * - No node near self (0x2A79D0): take the nearest link and return without one or with a
 *   missing end (0x2A79E0, 0x2A7A80, 0x2A7A88); search from its first end, drop the first
 *   route node when the second is the link's other end (0x2A7AC4..0x2A7B48), head for the
 *   point on the link func_00156BE8 gives (0x2A7B9C), and for the first route node with
 *   storedWait 1 when it is in sight (0x2A7C48..0x2A7C68). */
__attribute__((section(".text.func_002A74E0")))
void func_002A74E0(cGameObj *self, cVec *pos, int flag)
{
    PathBlock *path;
    PathNode *goal;
    PathNode *start;
    PathNode *n;
    int goalIdx;
    unsigned short startIdx;
    int depth;
    float len;

    cVec tgt;
    {
        cVec up;
        cVec_set4(&up, 0.0f, D_005CAC90.rate, 0.0f, 1.0f);
        TRI_ADD(tgt, pos, &up);
    }
    CVEC_PUT(&self->stored, tgt);
    self->storedWait = 1;
    cVec here;
    {
        cVec up;
        cVec_set4(&up, 0.0f, D_005CAC90.rate, 0.0f, 1.0f);
        TRI_ADD(here, self->pos, &up);
    }
    {
        cVec d;
        TRI_SUB(d, &here, &tgt);
        len = sqrtf(capVu0LengthSq(&d));
    }
    if (len < 30.0f) {
        depth = 16;
    } else {
        depth = (int)((len - 30.0f) * 0.25f) + 16;
        if (depth >= 64) {
            depth = 64;
        }
    }
    if (__builtin_fabsf(pos->y - self->pos->y) > 3.0f) {
        depth = depth * 24 / 16;
    }
    if (D_00747A50 == 0x300) {
        depth = depth * 20 / 16;
    } else if (D_00747A50 == 0x700) {
        depth = depth / 2;
    }
    if (!ChkLine(&here, &tgt, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)
        || (goal = func_002A7CD0(&tgt, 1)) == 0) {
        self->storedWait = 1;
        self->unk510 = len;
        return;
    }
    /* cGame.path is a byte block (cGame.h:34); PathBlock above is its layout. */
    path = (PathBlock *)D_005CAC90.path;
    start = func_002A7CD0(&here, 1);
    startIdx = start ? start - path_nodes(path) : 0xFFFF;
    if (start) {
        CVEC_PUT(&self->stored, start->pos);
        self->unk510 = len;
        self->storedWait = 0;
        goalIdx = goal - path_nodes(path);
        self->unk510 = func_0031BE88(path, ROUTE(self), 16, startIdx, goalIdx, depth);
        n = path_node(path, ROUTE(self)[0]);
        if (!n || ROUTE(self)[0] == goalIdx) {
            CVEC_PUT(&self->stored, tgt);
            self->storedWait = 1;
            return;
        }
        CVEC_PUT(&self->stored, n->pos);
        self->storedWait = 0;
        if (ROUTE(self)[0] == goalIdx) {
            return;
        }
        if (ROUTE(self)[1] != goalIdx && ROUTE(self)[2] != 0xFFFF) {
            n = path_node(path, ROUTE(self)[2]);
            if (n && !ChkLine(&here, &n->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                CVEC_PUT(&self->stored, n->pos);
                self->storedWait = 0;
                return;
            }
        }
        if (ROUTE(self)[0] != goalIdx && ROUTE(self)[1] != 0xFFFF) {
            n = path_node(path, ROUTE(self)[1]);
            if (n && !ChkLine(&here, &n->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                CVEC_PUT(&self->stored, n->pos);
                self->storedWait = 0;
            }
        }
    } else {
        PathLink *link = func_002A8038(&here, 1);
        PathNode *a;
        PathNode *b;

        if (!link) {
            return;
        }
        /* 0x5A4 is bytes in cGameObj.h:131; retail stores the link number as a short (sh at
         * 0x2A7A0C). */
        *(short *)self->unk5A4 = link - path_links(path);
        a = path_node(path, link->a);
        b = path_node(path, link->b);
        if (!a || !b) {
            return;
        }
        self->unk510 = func_0031BE88(path, ROUTE(self), 16, link->a, goal - path_nodes(path),
                                     depth);
        if (ROUTE(self)[1] == link->b) {
            __builtin_memcpy(&ROUTE(self)[0], &ROUTE(self)[1], 15 * sizeof(int));
        }
        cVec perp;
        Triangle_edgePerp(&perp, &a->pos, &b->pos, &here);
        cVec hit;
        cVec q;
        TRI_ADD(q, &here, &perp);
        func_00156BE8(&hit, &a->pos, &b->pos, &here, &q);
        CVEC_PUT(&self->stored, hit);
        self->storedWait = 0;
        if (ROUTE(self)[0] != 0xFFFF) {
            n = path_node(path, ROUTE(self)[0]);
            if (n && !ChkLine(&here, &n->pos, 0, 0, 7, 0x60, 0, 0, 0, 0, 0, 0, 1)) {
                CVEC_PUT(&self->stored, n->pos);
                self->storedWait = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002A74E0);
#endif

}
