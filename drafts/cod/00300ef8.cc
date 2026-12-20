/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, as sn, fp_hazard_rules fdiv) so the block-scope temporaries share
 * stack slots the way retail's do (0x300EF8).
 * Not matching yet: 1566 words against retail's 1574. Retail keeps the constant 1 in s6 from its
 * delay slot at 0x301C30 to the moveMode test at 0x302060, so it saves fp as well and its frame
 * is 0x150 (0x140 here); retail computes the two random-or-bit flags as one value tested with
 * sltu (0x3012C4..0x30133C); and much of the rest is scheduled differently. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cNode.h"
#include "godhand/cNodeFn.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/espSys.h"
#include "godhand/espSpawn.h"
#include "godhand/rand.h"

/* The colour c times s, and a plus b. Mode 0's mix (0x3022D8..0x30244C) gets retail's stack
 * temporaries with these taking references and all three calls in one expression. */
static inline FxTrailColor xcolScale(const FxTrailColor &c, float s)
{
    FxTrailColor r = c;

    r.r *= s;
    r.g *= s;
    r.b *= s;
    r.a *= s;
    return r;
}

static inline FxTrailColor xcolAdd(const FxTrailColor &a, const FxTrailColor &b)
{
    FxTrailColor r = a;

    r.r += b.r;
    r.g += b.g;
    r.b += b.b;
    r.a += b.a;
    return r;
}

/* Set up a node from spawn record rec and request req (espSpawn.h).
 * - Lock: req->part when it is -3, -2 or 0 and up, else rec->lock; any lock but -4 attaches
 *   self to emitter (0x300F68..0x300F88).
 * - Textures: (t32Kind, t32Idx), or (0, 0xFF) when that is missing (0x300FC0); t32b is
 *   (t32Kind, t32IdxB) when rec->flags has 0x8000000, else the same (0x300FEC).
 * - Owner: rec->u.flags0 0x200 or rec->lock -4 clears self->flags 0x800000 and 0x1000000 and
 *   drops the owner (0x301060); otherwise rec->u.flags0 0x80000, 0x40000 and 0x20000 set or
 *   clear self->flags bits 31..29, and self->flags gets 0x1000000 (0x301084).
 * - self->flags bits from the record (0x3010C4..0x301370); 0x10000000 and 0x8000000 are a
 *   random bit when rec->u.flags0 has 0x800000 or 0x400000 (0x3012C4, 0x301318).
 * - Frame: random below cols * rows when rec->u.flags0 has 0x1000, else rec->frame when it is
 *   0..cols * rows - 1, else 0 (0x301404); frame count rec->frameNum, or cols * rows when that
 *   is 0 or less (0x301464); life req->life, or rec->life when that is 0; -1 for 0 (0x301480).
 * - Scale by scaleMode (0x3014A0): 2 a wave; 1 or rec->u.flags0 0x800 keyframes; else a speed.
 * - Position by posMode (0x30188C): 0 one random offset on the axes rec->u.flags0 bits 6..4
 *   pick, 1 a random offset per axis; mirror (req->flags bit 7) negates y and z.
 * - Rotation by rotMode (0x301AB4): 0 random on the axes rec->u.flags0 bits 31..29 pick, 1
 *   random per axis; lock -4 adds req->trans less (256, 224) unless rec->flags has 0x800000,
 *   then divides by req->scale; rec->flags 0x200000 adds a sine and cosine wave (0x301C24).
 * - Velocity by moveMode, 0 for 2 and up (0x301DE8): 0 a random direction around rec->dir at a
 *   random speed, 1 random per axis.
 * - Colour by colorMode (0x302150); in modes 0 and 1 a request colour other than white goes
 *   into rgba (0x302188); mode 0 mixes in a random colour by colorT (0x3022D8).
 * - rec->u.flags0 0x1000000 negates rot when func_0031D108 is above 0 (0x302664); rec->flags
 *   0x40000 or 0x8000 copy the owner's mode and phase (0x30271C). */
__attribute__((section(".text.func_00300EF8")))
void func_00300EF8(espSpawnNode *self, void *emitter, espSpawn *rec, espSpawnReq *req,
                   unsigned short a4, cGameObj *owner, int a6, int a7, int parent, int a9,
                   unsigned int emitFlags, unsigned int seed, unsigned short span)
{
    cVec v;
    cVec w;
    cVec u;
    unsigned long mirror;
    unsigned long fw;
    unsigned long fbit;
    int on;
    int lock;
    void *t32;
    unsigned int idx;
    short life;
    int n;

    self->seed = seed;
    self->unk23C = a4;
    /* unsigned long is 64-bit under SN: retail shifts with dsrl (0x300F50). */
    mirror = req->flags >> 7 & 1;
    self->unk108 = a6;
    self->owner = owner;
    self->unk10C = a7;
    self->unk120 = req->unk78;
    {
        int part = req->part;

        lock = rec->lock;
        if (part >= -3 && part != -1)
            lock = part;
    }
    if (lock != -4)
        func_002B5D58(self, emitter);
    self->span = span;
    self->unk104 = parent;
    self->rec = rec;
    self->unk101 = rec->unk12A;
    t32 = espSys_getEffT32Addr(D_007419A0, rec->t32Kind, rec->t32Idx);
    if (t32 == 0)
        t32 = espSys_getEffT32Addr(D_007419A0, 0, 0xFF);
    self->t32 = t32;
    if (rec->flags & 0x8000000)
        t32 = espSys_getEffT32Addr(D_007419A0, self->rec->t32Kind, self->rec->t32IdxB);
    self->t32b = t32;
    self->unk23A = a9;
    self->rows = rec->rows;
    self->cols = rec->cols;
    self->unk214 = rec->unk010;
    self->unk218 = rec->unk014;
    /* The clearing arm first, as retail lays it out (0x301060; the other arm 0x301084). */
    if ((rec->u.flags0 & 0x200) || rec->lock == -4) {
        self->flags &= ~0x800000;
        self->flags &= ~0x1000000;
        self->owner = 0;
    } else {
        self->unk210 = rec->unk008;
        if (rec->u.flags0 & 0x80000)
            self->flags |= 0x80000000;
        else
            self->flags &= ~0x80000000;
        if (rec->u.flags0 & 0x40000)
            self->flags |= 0x40000000;
        else
            self->flags &= ~0x40000000;
        if (rec->u.flags0 & 0x20000)
            self->flags |= 0x20000000;
        else
            self->flags &= ~0x20000000;
        self->flags |= 0x1000000;
    }
    /* Byte 1: retail reads bit 8 with lbu 0x1 (0x301140). */
    if (rec->u.flagByte[1] & 1)
        self->flags |= 0x100000;
    else
        self->flags &= ~0x100000;
    /* Lucas's 64-bit bit test: retail's lw + dsrl + andi (0x301174). */
    fw = rec->u.flags0;
    fbit = fw >> 3 & 1;
    if (fbit)
        self->flags |= 0x80000;
    else
        self->flags &= ~0x80000;
    if (rec->u.flags0 & 0x1)
        self->flags |= 0x1000;
    else
        self->flags &= ~0x1000;
    if (rec->flags & 0x4000000)
        self->flags |= 0x800;
    else
        self->flags &= ~0x800;
    if (rec->flags & 0x2000000)
        self->flags |= 0x400;
    else
        self->flags &= ~0x400;
    if (rec->flags & 0x1000000)
        self->flags |= 0x200;
    else
        self->flags &= ~0x200;
    if (!(rec->flags & 0x2000)) {
        if (emitFlags & 0x1000000)
            self->flags |= 0x100;
        else
            self->flags &= ~0x100;
    }
    if (req->flags & 0x40)
        self->flags &= ~0x100;
    if (rec->flags & 0x80000)
        self->flags |= 0x80;
    else
        self->flags &= ~0x80;
    if (rec->u.flags0 & 0x800000)
        on = func_0031D098(&self->seed) & 1;
    else
        on = (rec->u.flags0 & 0x4000) != 0;
    if (on)
        self->flags |= 0x10000000;
    else
        self->flags &= ~0x10000000;
    if (rec->u.flags0 & 0x400000)
        on = func_0031D098(&self->seed) & 1;
    else
        on = (rec->u.flags0 & 0x2000) != 0;
    if (on)
        self->flags |= 0x8000000;
    else
        self->flags &= ~0x8000000;
    self->unk103 = rec->unk0BF;
    if (rec->u.flags0 & 0x200000)
        self->flags |= 0x4000000;
    else
        self->flags &= ~0x4000000;
    if (rec->u.flags0 & 0x100000)
        self->flags |= 0x2000000;
    else
        self->flags &= ~0x2000000;
    {
        unsigned char v = rec->unk130;

        self->unk23F = v;
        self->unk23E = v;
        self->unk240 = v;
    }
    idx = 0;
    if (rec->u.flags0 & 0x1000) {
        idx = func_0031D098(&self->seed) % (rec->cols * rec->rows);
    } else if (rec->frame >= 0) {
        idx = rec->frame;
        if (!(rec->frame < rec->cols * rec->rows))
            idx = 0;
    }
    self->frame = idx;
    n = rec->frameNum;
    if (n <= 0)
        n = rec->cols * rec->rows;
    self->frameNum = n;
    life = req->life != 0 ? req->life : rec->life;
    self->life = life;
    if (life == 0)
        self->life = -1;
    {
        int mode = rec->scaleMode;

        self->scaleMode = mode;
        if (mode == 2) {
            self->s.wave.x = rec->sx + rec->sa * func_0031D108(&self->seed);
            self->s.wave.y = rec->sy + rec->sb * func_0031D108(&self->seed);
            self->s.wave.vx = rec->s.wave.vx;
            self->s.wave.vy = rec->s.wave.vy;
            self->s.wave.dampX = rec->s.wave.dampX;
            self->s.wave.dampY = rec->s.wave.dampY;
            self->s.wave.ampX = rec->s.wave.ampX;
            self->s.wave.ampY = rec->s.wave.ampY;
            self->s.wave.speedX = rec->s.wave.speedX;
            self->s.wave.phaseX = 0;
            self->s.wave.speedY = rec->s.wave.speedY;
            self->s.wave.phaseY = 0;
            if (req->scale != 1.0f) {
                self->s.wave.x *= req->scale;
                self->s.wave.y *= req->scale;
                self->s.wave.vx *= req->scale;
                self->s.wave.vy *= req->scale;
                /* (short): g++ warns on a float assigned to a short. */
                self->s.wave.ampX = (short)(self->s.wave.ampX * req->scale);
                self->s.wave.ampY = (short)(self->s.wave.ampY * req->scale);
            }
            fw = rec->u.flagByte[1];
                fbit = fw >> 7;
                if (fbit)
                self->s.wave.y = self->s.wave.x;
            v.w = 1.0f;
            v.x = self->s.wave.x;
            v.y = self->s.wave.y;
            v.z = 1.0f;
            if (v.x == 0.0f && v.y == 0.0f) {
                v.y = 0.00001f;
                v.x = 0.00001f;
            }
            cNode_setLocalScale(&self->base, &v);
        } else {
            v.x = rec->sx;
            v.w = 1.0f;
            v.y = rec->sy;
            v.z = 1.0f;
            if (mode == 1 || (rec->u.flags0 & 0x800)) {
                float f = rec->s.key[0].v;

                v.x = v.x * f;
                v.y = v.y * f;
                fw = rec->u.flagByte[1];
                fbit = fw >> 7;
                if (fbit)
                    v.y = v.x;
            } else {
                float vx;
                float maxX;
                float vy;
                float maxY;

                CVEC_MUL_SCALAR(v, req->scale);
                maxX = rec->s.speed.maxX * v.x;
                vx = rec->sa * v.x;
                v.x = v.x * func_0031D168(&self->seed, rec->s.speed.loX, rec->s.speed.hiX);
                fw = rec->u.flagByte[1];
                fbit = fw >> 7;
                if (fbit) {
                    maxY = vx;
                    v.y = v.x;
                    vy = maxY;
                } else {
                    maxY = rec->s.speed.maxY * v.y;
                    vy = rec->sb * v.y;
                    v.y = v.y * func_0031D168(&self->seed, rec->s.speed.loY, rec->s.speed.hiY);
                }
                self->s.speed.vx = vx;
                self->s.speed.vy = vy;
                self->s.speed.maxX = maxX;
                self->s.speed.maxY = maxY;
            }
            if (v.x == 0.0f && v.y == 0.0f) {
                v.y = 0.00001f;
                v.x = 0.00001f;
            }
            v.z = 1.0f;
            cNode_setLocalScale(&self->base, &v);
            if (self->scaleMode == 1 || (rec->u.flags0 & 0x800)) {
                float rx;
                float ry;
                float x;

                self->flags |= 0x400000;
                self->s.keys.key[0] = rec->s.key[0];
                self->s.keys.key[1] = rec->s.key[1];
                self->s.keys.key[2] = rec->s.key[2];
                self->s.keys.key[3] = rec->s.key[3];
                rx = rec->sa * func_0031D108(&self->seed);
                ry = rec->sb * func_0031D108(&self->seed);
                x = (rec->sx + rx) * req->scale;
                self->s.keys.x = x;
                self->s.keys.y = (rec->sy + ry) * req->scale;
                fw = rec->u.flagByte[1];
                fbit = fw >> 7;
                if (fbit)
                    self->s.keys.y = x;
            }
        }
    }
    {
        int mode;

        v.x = rec->pos[0];
        v.y = rec->pos[1];
        v.z = rec->pos[2];
        v.w = 1.0f;
        mode = rec->posMode;
        if (mode == 0) {
            float r = func_0031D168(&self->seed, rec->posRand[0], rec->posRand[1]);

            fw = rec->u.flags0;
            fbit = fw >> 6 & 1;
            if (fbit)
                v.x += r;
            fw = rec->u.flags0;
            fbit = fw >> 5 & 1;
            if (fbit)
                v.y += r;
            fw = rec->u.flags0;
            fbit = fw >> 4 & 1;
            if (fbit)
                v.z += r;
            if (!mirror)
                CVEC_INIT_XYZ(w, rec->trans[0], rec->trans[1], rec->trans[2])
            else
                CVEC_INIT_XYZ(w, rec->trans[0], -rec->trans[1], -rec->trans[2])
            self->rot[0] = w.x;
            self->rot[1] = w.y;
            self->rot[2] = w.z;
        } else if (mode == 1) {
            CVEC_INIT_XYZ(w, rec->trans[0], rec->trans[1], rec->trans[2]);
            v.x += func_0031D108(&self->seed) * rec->posRand[0];
            v.y += func_0031D108(&self->seed) * rec->posRand[1];
            v.z += func_0031D108(&self->seed) * rec->posRand[2];
            w.x += func_0031D108(&self->seed) * rec->transRand[0];
            w.y += func_0031D108(&self->seed) * rec->transRand[1];
            w.z += func_0031D108(&self->seed) * rec->transRand[2];
            if (mirror) {
                w.z = -w.z;
                w.y = -w.y;
            }
            self->rot[0] = w.x;
            self->rot[1] = w.y;
            self->rot[2] = w.z;
        }
        if (mirror) {
            v.y = -v.y;
            v.z = -v.z;
        }
        func_002B6230(&self->base, &v);
        CVEC_INIT_XYZ(w, rec->rot[0], rec->rot[1], rec->rot[2]);
        mode = rec->rotMode;
        if (mode == 0) {
            float lo = rec->rotRand[0];
            float hi = rec->rotRand[1];

            if (rec->u.flags0 & 0x80000000)
                w.x += func_0031D168(&self->seed, lo, hi);
            if (rec->u.flags0 & 0x40000000)
                w.y += func_0031D168(&self->seed, lo, hi);
            if (rec->u.flags0 & 0x20000000)
                w.z += func_0031D168(&self->seed, lo, hi);
        } else if (mode == 1) {
            w.x += func_0031D108(&self->seed) * rec->rotRand[0];
            w.y += func_0031D108(&self->seed) * rec->rotRand[1];
            w.z += func_0031D108(&self->seed) * rec->rotRand[2];
        }
        if (lock == -4) {
            if (!(rec->flags & 0x800000)) {
                CVEC_ADD_TO(w, &req->trans);
                w.x -= 256.0f;
                w.y -= 224.0f;
            }
            CVEC_MUL_SCALAR(w, 1.0f / req->scale);
        }
        if (rec->flags & 0x200000) {
            float a = (rec->unk2B3 + rec->unk2B8 * func_0031D108(&self->seed)) * 0.03141593f;
            float s;

            self->waveA = a;
            self->waveC = a;
            self->waveB = a;
            self->waveAmp = rec->unk2B9 * 0.01f * func_0031D108(&self->seed) + 1.0f;
            s = rec->unk2BA * 0.0001f * func_0031D108(&self->seed) + 0.01f;
            self->waveSpeed = s;
            self->waveSpeed = s * rec->unk2BC;
        }
        if (req->scale != 1.0f) {
            CVEC_MUL_SCALAR(w, req->scale);
            self->waveAmp *= req->scale;
        }
        if (mirror) {
            w.x = -w.x;
            self->waveAmp = -self->waveAmp;
        }
        if (rec->flags & 0x200000) {
            w.x += rec->wave[0] * capVu0Sin(self->waveA) * self->waveAmp;
            w.y += rec->wave[1] * capVu0Cos(self->waveB) * self->waveAmp;
            w.z += rec->wave[2] * capVu0Cos(self->waveC) * self->waveAmp;
        }
        cNode_setLocalTranslation(&self->base, &w);
    }
    {
        CVEC_ZERO(u);
        self->moveMode = rec->moveMode;
        if (rec->moveMode >= 2)
            self->moveMode = 0;
        if (self->moveMode == 0) {
            cVec d;
            cVec n;
            cVec m;
            cVec t;
            float r;

            CVEC_INIT_XYZ(d, rec->dir[0], rec->dir[1], rec->dir[2]);
            u.x = d.x;
            u.y = d.y;
            u.z = d.z;
            cVec_unitOf(&n, &u);
            VU0_LQC2_SQC2_MEM(4, &d, &n);
            r = rec->dirRand;
            u.x = d.x;
            u.y = d.y;
            u.z = d.z;
            if (rec->u.flags0 & 0x10000000)
                u.x += func_0031D108(&self->seed) * r;
            if (rec->u.flags0 & 0x8000000)
                u.y += func_0031D108(&self->seed) * r;
            if (rec->u.flags0 & 0x4000000)
                u.z += func_0031D108(&self->seed) * r;
            cVec_unitOf(&t, &u);
            VU0_LQC2_SQC2_MEM(4, &m, &t);
            {
                float sp = rec->speed + rec->speedRand * func_0031D108(&self->seed);

                VU0_LQC2_SQC2_MEM(4, &t, &m);
                CVEC_MUL_SCALAR(t, sp);
                VU0_LQC2_SQC2_MEM(4, &n, &t);
            }
            VU0_LQC2_SQC2_MEM(4, &t, &n);
            CVEC_MUL_SCALAR(t, req->scale);
            VU0_LQC2_SQC2_MEM(4, &d, &t);
            u.x = d.x;
            u.y = d.y;
            u.z = d.z;
            if (mirror)
                u.x = -d.x;
            self->vel[0] = u.x;
            self->vel[1] = u.y;
            self->vel[2] = u.z;
            self->unk130 = rec->unk0A4;
            self->unk138 = rec->unk0A8 * req->scale;
        } else if (self->moveMode == 1) {
            float a = func_0031D108(&self->seed);
            float b = func_0031D108(&self->seed);
            float c = func_0031D108(&self->seed);

            u.x = (rec->dir[0] + rec->speed * a) * req->scale;
            u.y = (rec->dir[1] + rec->unk0A8 * b) * req->scale;
            u.z = (rec->dir[2] + rec->dirRand * c) * req->scale;
            if (mirror)
                u.x = -u.x;
            self->vel[0] = u.x;
            self->vel[1] = u.y;
            self->vel[2] = u.z;
            self->unk130 = rec->unk0A4;
            if (!mirror)
                self->unk134 = rec->speedRand * req->scale;
            else
                self->unk134 = -(rec->speedRand * req->scale);
            self->unk138 = rec->unk0B4 * req->scale;
            self->unk13C = rec->unk0B8 * req->scale;
        }
    }
    {
        FxTrailColor c;
        FxTrailColor *c_ = &c;

        self->colorMode = rec->colorMode;
        c_->r = 1.0f;
        c_->g = 1.0f;
        c_->b = 1.0f;
        c_->a = 1.0f;
        switch (self->colorMode) {
        case 0:
            c.a = rec->col[0].f[1];
            c.r = rec->col[1].f[3];
            c.g = rec->col[1].f[4];
            c.b = rec->col[1].f[5];
            break;
        case 1:
            c.a = rec->col[0].f[3];
            c.r = rec->col[0].f[0];
            c.g = rec->col[0].f[1];
            c.b = rec->col[0].f[2];
            break;
        }
        if (req->color.r != 1.0f || req->color.g != 1.0f || req->color.b != 1.0f ||
            req->color.a != 1.0f) {
            switch (self->colorMode) {
            case 0:
            case 1:
                self->unk186 |= 1;
                /* (unsigned char): g++ warns on a float assigned to a byte. */
                self->rgba[0] = (unsigned char)(req->color.r * 255.0f);
                self->rgba[1] = (unsigned char)(req->color.g * 255.0f);
                self->rgba[2] = (unsigned char)(req->color.b * 255.0f);
                self->rgba[3] = (unsigned char)(req->color.a * 255.0f);
                break;
            }
        }
        if (rec->flags & 0x4000)
            /* (unsigned char): as for rgba. */
            self->unk185 = (unsigned char)(func_0031D0C0(&self->seed) * 255.0f);
        if (self->colorMode == 0) {
            float t = rec->colorT;
            FxTrailColor rnd;

            rnd.r = func_0031D0C0(&self->seed);
            rnd.g = func_0031D0C0(&self->seed);
            rnd.b = func_0031D0C0(&self->seed);
            rnd.a = c.a;
            c = xcolAdd(xcolScale(rnd, t), xcolScale(c, 1.0f - t));
            self->colorT = t;
            self->color2 = c;
            self->color = c;
        } else {
            self->colorT = 0.0f;
            self->color = c;
        }
        switch (self->colorMode) {
        case 0:
            self->col[0] = rec->col[0];
            self->col[1] = rec->col[1];
            self->col[2] = rec->col[2];
            self->col[3] = rec->col[3];
            self->col[1].f[3] = c.r;
            self->col[1].f[4] = c.g;
            self->col[1].f[5] = c.b;
            break;
        case 1:
            self->col[0].f[0] = rec->col[0].f[0];
            self->col[0].f[1] = rec->col[0].f[1];
            self->col[0].f[2] = rec->col[0].f[2];
            self->col[0].f[3] = rec->col[0].f[3];
            self->col[0].f[4] = rec->col[0].f[4];
            self->col[0].f[5] = rec->col[0].f[5];
            self->col[1].f[0] = rec->col[1].f[0];
            self->col[1].f[1] = rec->col[1].f[1];
            self->col[1].f[2] = rec->col[1].f[2];
            self->col[1].f[3] = rec->col[1].f[3];
            self->col[1].f[4] = rec->col[1].f[4];
            self->col[1].f[5] = rec->col[1].f[5];
            break;
        }
    }
    self->unk247 = rec->unk129;
    self->unk24A = rec->unk134;
    self->unk24B = rec->unk135;
    self->unk276 = rec->unk2CA;
    self->unk254 = -rec->unk138;
    if ((rec->u.flags0 & 0x1000000) && func_0031D108(&self->seed) > 0.0f) {
        cVec r;

        CVEC_INIT_XYZ(r, self->rot[0], self->rot[1], self->rot[2]);
        CVEC_MUL_SCALAR(r, -1.0f);
        self->rot[0] = r.x;
        self->rot[1] = r.y;
        self->rot[2] = r.z;
    }
    if (rec->flags & 0x40000) {
        if (self->owner != 0) {
            self->ownerMode = self->owner->mode;
            self->ownerPhase = self->owner->phase;
        }
    } else if ((rec->flags & 0x8000) && self->owner != 0) {
        self->ownerMode = self->owner->mode;
        self->ownerPhase = self->owner->phase;
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_00300EF8);
#endif

}
