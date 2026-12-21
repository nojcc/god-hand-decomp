/* sn-2.95.3-136 */
/* func_001311A0: moves the grid's sphere (hitPos, radius) out of the collision bodies it
 * hits. Its only caller is func_001321D8 (jal at 0x1324D8).
 * - Walks the body list at 0x190 (0x1311E4), skipping bodies without flags bit 1
 *   (0x131210). Sets the query box to hitPos -/+ radius (0x13121C..0x1312B8) and skips the
 *   body when func_00133408 returns 0 (0x1312CC).
 * - Type 1, a board (0x1312D8), and type 2, a box's six faces (0x1312E0): a face is
 *   skipped when kind & mask is 0 (0x1312FC, 0x131868) or attr & exclude is not
 *   (0x131310, 0x13187C). Corners come from D_0041D630 and D_0041D640; the normal is a
 *   cross of two edges (0x1313E0). The face is skipped when the normal's dot with all four
 *   unit vectors from hitPos to its corners is >= 0 (0x131670..0x1316C0).
 * - When SphereSquare hits (0x1316E0, 0x131C68): the hit point takes y from 0x104
 *   (0x131714), and hitPos becomes hit - (hit - hitPos) * radius / d, with d the x-z
 *   distance (0x1316FC..0x131778). The face goes into hitFaces while hitCount < room
 *   (0x131780..0x1317AC); id is added to the body's ids if absent and idNum < 8
 *   (0x1317B0..0x131818); hit = 1 (0x131824).
 * What differs from retail: id stays in s8, where retail keeps it at sp+0xA0 (0x1311DC)
 * and reloads it (0x1317D4); retail also keeps sp+0x20, sp+0x40 and sp+0x50 on the stack
 * (0x131200..0x131208), and case 2's pointers and counter (0x13182C..0x13185C), so its
 * frame is 0x180, here 0x170; retail interleaves the box copies' loads and stores
 * (0x131258..0x13126C, 0x1312A4..0x1312B8), ours loads first. */
extern "C" {

#include "include_asm.h"
#include "godhand/cGrid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"
#include "godhand/vu0.h"

#ifdef NON_MATCHING

/* The corner orders: one quad for a board, six for a box (asm/data/cod/31B580.rodata.s:10449,
 * 10458). No header declares them. */
extern int D_0041D630[4];
extern int D_0041D640[6][4];
/* Declared locally as in src/cod/00135ec8.c:5. */
extern float sceVu0InnerProduct(void *a0, void *a1);
/* Defined at src/cod/00135d50.c:9; no header declares it. */
extern int SphereSquare(cVec *center, float radius, cVec *a, cVec *b, cVec *c, cVec *d,
                        cVec *hit);

/* dst = the unit vector from c to corner: a subtract into res, a by-value copy into arg,
 * cVec_unitOf back into res and a copy into cpy, in the slots retail gives each
 * (0x131420..0x1314B0 in case 1, 0x1319A8..0x131A38 in case 2).
 * cVec_unitOf divides only when the length is > 0 (0x131450). */
#define UNIT_TO(dst, corner, cpy, arg, res) \
    { \
        VU0_ZERO_VSUB_XYZ_MEM(&(res), 0, corner, c); \
        CVEC_COPY(arg, &(res)); \
        cVec_unitOf(&(res), &(arg)); \
        CVEC_COPY(cpy, &(res)); \
        (dst).x = (cpy).x; \
        (dst).y = (cpy).y; \
        (dst).z = (cpy).z; \
    }

#define PUSH_OUT(v) \
    { \
        float dx = self->hitPos.x - hit.x; \
        float dz = self->hitPos.z - hit.z; \
        float d; \
 \
        hit.y = self->unk104; \
        d = dx * dx + dz * dz; \
        sceVu0SubVector(&v, &hit, c); \
        sceVu0ScaleVector(&v, &v, self->radius); \
        FPU_SQRT_S(d, d); \
        sceVu0DivVector(&v, &v, d); \
        sceVu0SubVector(&v, &hit, &v); \
        c->x = v.x; \
        c->y = v.y; \
        c->z = v.z; \
    }

/* hitFaces is a void * (cGrid.h); 0012ed60.cc:76 stores a void * argument in it.
 * (unsigned int) on room: retail compares it with hitCount by sltu (0x131790), and cGrid.h
 * declares room int. */
#define LOG_HIT(face) \
    { \
        if (self->hitFaces != 0 && self->hitCount < (unsigned int)self->room) { \
            ((cCollFace **)self->hitFaces)[self->hitCount] = face; \
            self->hitCount++; \
        } \
        { \
            unsigned int n = body->idNum; \
            int add = 1; \
 \
            if (n < 8) { \
                unsigned int k; \
 \
                for (k = 0; k < n; k++) { \
                    if (body->ids[k] == id) { \
                        add = 0; \
                        break; \
                    } \
                } \
                if (add) { \
                    body->ids[n] = id; \
                    body->idNum++; \
                } \
            } \
        } \
        self->hit = 1; \
    }

/* Retail reads the flags with lwu (0x13120C), from an unsigned int widened to a long. */
__attribute__((section(".text.func_001311A0")))
void func_001311A0(cGrid *self, int id)
{
    cVec hit;
    cCollisionScrollSolid *body;
    long flags;

    CVEC_ZERO(hit);
    for (body = self->bodies; body != 0; body = body->next) {
        flags = (unsigned int)body->flags;
        if ((flags & 1) == 0)
            continue;
        {
            cVec t;
            float r;

            r = self->radius;
            CVEC_INIT_XYZ(t, self->hitPos.x - r, self->hitPos.y - r, self->hitPos.z - r);
            CVEC_ASSIGN_VEC(self->boxMin, t);
            r = self->radius;
            CVEC_INIT_XYZ(t, self->hitPos.x + r, self->hitPos.y + r, self->hitPos.z + r);
            CVEC_ASSIGN_VEC(self->boxMax, t);
        }
        if (func_00133408(self, &self->boxMin.x, &self->boxMax.x, &body->min.x,
                          &body->max.x) == 0)
            continue;
        switch (body->type) {
        case 1:
            {
                cCollFace *face = &body->u.board.face;
                cVec *q[4];
                cVec normal;
                cVec e0;
                cVec e1;
                cVec t;
                cVec n[4];
                cVec *c;
                cVec *p;
                int k;

                if (!(face->kind & self->mask))
                    break;
                if (face->attr & self->exclude)
                    break;
                q[0] = &body->u.board.corner[D_0041D630[0]];
                q[1] = &body->u.board.corner[D_0041D630[1]];
                q[2] = &body->u.board.corner[D_0041D630[2]];
                q[3] = &body->u.board.corner[D_0041D630[3]];
                CVEC_ZERO(normal);
                VU0_ZERO_VSUB_XYZ_MEM(&e1, 0, q[1], q[0]);
                CVEC_COPY(e0, &e1);
                VU0_ZERO_VSUB_XYZ_MEM(&t, 0, q[3], q[0]);
                CVEC_COPY(e1, &t);
                c = &self->hitPos;
                sceVu0OuterProduct(&normal, &e0, &e1);
                sceVu0Normalize(&normal, &normal);
                p = n;
                k = 3;
                do {
                    cVec_zero(p);
                    p++;
                } while (--k != -1);
                UNIT_TO(n[0], q[0], e0, e1, t);
                UNIT_TO(n[1], q[1], e0, e1, t);
                UNIT_TO(n[2], q[2], e0, e1, t);
                UNIT_TO(n[3], q[3], e0, e1, t);
                if (sceVu0InnerProduct(&normal, &n[0]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &n[1]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &n[2]) >= 0.0f
                    && sceVu0InnerProduct(&normal, &n[3]) >= 0.0f)
                    break;
                if (SphereSquare(c, self->radius, q[0], q[1], q[2], q[3], &hit) == 0)
                    break;
                PUSH_OUT(e0);
                LOG_HIT(face);
            }
            break;
        case 2:
            {
                unsigned int i;

                for (i = 0; i < 6; i++) {
                    cCollFace *face = &body->u.box.face[i];
                    cVec *q[4];
                    cVec normal;
                    cVec *c;
                    cVec *p;
                    int k;

                    if (!(face->kind & self->mask))
                        continue;
                    if (face->attr & self->exclude)
                        continue;
                    q[0] = &body->u.box.corner[D_0041D640[i][0]];
                    q[1] = &body->u.box.corner[D_0041D640[i][1]];
                    q[2] = &body->u.box.corner[D_0041D640[i][2]];
                    q[3] = &body->u.box.corner[D_0041D640[i][3]];
                    CVEC_ZERO(normal);
                    {
                        cVec e0;
                        cVec e1;
                        cVec t;

                        VU0_ZERO_VSUB_XYZ_MEM(&e1, 0, q[1], q[0]);
                        CVEC_COPY(e0, &e1);
                        VU0_ZERO_VSUB_XYZ_MEM(&t, 0, q[3], q[0]);
                        CVEC_COPY(e1, &t);
                        c = &self->hitPos;
                        sceVu0OuterProduct(&normal, &e0, &e1);
                        sceVu0Normalize(&normal, &normal);
                    }
                    {
                        cVec n[4];
                        cVec v;
                        cVec a;
                        cVec res;

                        p = n;
                        k = 3;
                        do {
                            cVec_zero(p);
                            p++;
                        } while (--k != -1);
                        UNIT_TO(n[0], q[0], v, a, res);
                        UNIT_TO(n[1], q[1], v, a, res);
                        UNIT_TO(n[2], q[2], v, a, res);
                        UNIT_TO(n[3], q[3], v, a, res);
                        if (sceVu0InnerProduct(&normal, &n[0]) >= 0.0f
                            && sceVu0InnerProduct(&normal, &n[1]) >= 0.0f
                            && sceVu0InnerProduct(&normal, &n[2]) >= 0.0f
                            && sceVu0InnerProduct(&normal, &n[3]) >= 0.0f)
                            continue;
                        if (SphereSquare(c, self->radius, q[0], q[1], q[2], q[3], &hit) == 0)
                            continue;
                        PUSH_OUT(v);
                        LOG_HIT(face);
                    }
                }
            }
            break;
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_001311A0);
#endif

}
