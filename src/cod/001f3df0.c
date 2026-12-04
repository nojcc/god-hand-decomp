/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cScenario.h"
#include "godhand/ColiseumEmSelect.h"

typedef struct ColiseumSelectRing {
    short ringNo;                       /* 0x00 */
    unsigned short room;                /* 0x02 */
    char unk04[0x24];
} ColiseumSelectRing;

typedef struct ColiseumEmSelectWork {
    char unk000[0x08];
    int step;                           /* 0x08 */
    char unk00C[0x37A8 - 0x0C];
    ColiseumSelectRing entry;           /* 0x37A8 */
    short emA;                          /* 0x37D0 */
    char unk37D2[2];
    short emB;                          /* 0x37D4 */
} ColiseumEmSelectWork;

typedef struct ColiseumSelectResult {
    char unk00[0x10];
    short emA;                          /* 0x10 */
    short emB;                          /* 0x12 */
    char unk14[4];
    ColiseumSelectRing entry;           /* 0x18 */
} ColiseumSelectResult;

extern ColiseumSelectResult D_00568240;
extern unsigned char D_0074748C;
extern void ColiseumEmSelect_close(ColiseumEmSelect *self);
extern void cScenario_beginRoomJump_2C4548(cScenario *self, int room, float angle, void *pos, int a3, unsigned int t0, int t1);

static __inline__ int ColiseumEmSelect_getEmA(ColiseumEmSelectWork *self)
{
    return self->emA;
}

static __inline__ int ColiseumEmSelect_getEmB(ColiseumEmSelectWork *self)
{
    return self->emB;
}

/* Once the fade completes (bit 2 of D_0074748C), hands the chosen enemies and
 * ring entry to the battle state, closes the select screen, ends the soft
 * event, and jumps to the ring's room. The inline signed getters preserve
 * retail's lh loads for emA and emB (direct short copy narrows to lhu: 2
 * differing insns). */
__attribute__((section(".text.func_001F3DF0")))
void func_001F3DF0(ColiseumEmSelectWork *self)
{
    cVec pos;

    if (self->step == 0 && (D_0074748C >> 2) & 1) {
        D_00568240.emA = ColiseumEmSelect_getEmA(self);
        D_00568240.emB = ColiseumEmSelect_getEmB(self);
        ColiseumEmSelect_close((ColiseumEmSelect *)self);
        cScenario__endSoftEvent(D_003C2F84);
        D_00568240.entry = self->entry;
        switch (self->entry.room) {
        case 0x4F:
        default:
            pos.x = 3.6f;
            pos.y = 0.0f;
            pos.z = 0.6f;
            pos.w = 1.0f;
            cScenario_beginRoomJump_2C4548(D_003C2F84, 0x4F, -1.5882496f, &pos.x, 0, 0x80000000, 1);
            break;
        case 0x40:
            pos.x = 0.3f;
            pos.y = 1.0f;
            pos.z = 3.8f;
            pos.w = 1.0f;
            cScenario_beginRoomJump_2C4548(D_003C2F84, 0x40, -3.1415927f, &pos.x, 0, 0x80000000, 1);
            break;
        case 0x41:
            pos.x = 0.0f;
            pos.y = 1.0f;
            pos.z = 3.5f;
            pos.w = 1.0f;
            cScenario_beginRoomJump_2C4548(D_003C2F84, 0x41, 3.1415927f, &pos.x, 0, 0x80000000, 1);
            break;
        case 0x42:
            pos.x = 0.0f;
            pos.y = 1.0f;
            pos.z = 3.5f;
            pos.w = 1.0f;
            cScenario_beginRoomJump_2C4548(D_003C2F84, 0x42, 3.1415927f, &pos.x, 0, 0x80000000, 1);
            break;
        case 0x4E:
            pos.x = -3.0f;
            pos.y = 0.0f;
            pos.z = 8.4f;
            pos.w = 1.0f;
            cScenario_beginRoomJump_2C4548(D_003C2F84, 0x4E, -3.1415927f, &pos.x, 0, 0x80000000, 1);
            break;
        }
        self->step++;
    }
}
