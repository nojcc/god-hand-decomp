/* NON_MATCHING: 1 word differs (with fp_hazard_rules fdiv, extern_jtbl D_0042B380): retail masks
 * the first Casino_randRange result to 16 bits (andi 0xFFFF) before the multiply; only an (unsigned
 * short) cast on that call gives it. */
/* sn-2.95.3-136 */
#include "include_asm.h"
#include "godhand/Poker.h"
#include "godhand/cSnd.h"
#include "godhand/decCount.h"

#define POKER_STEP_WAIT     30          /* frames before the card is drawn and before it turns */
#define POKER_STATE_DOUBLE  0x10
#define POKER_DEAL_FRAMES   10          /* frames the card takes to fly into its slot */

#ifdef NON_MATCHING
/* Double-up draw: wait, draw the second card (when rigged, a card of a
 * random suit below or above the first card's rank, as the player did not
 * guess), fly it into the second slot, turn it over and go on to the
 * double-up result once it is shown. */
__attribute__((section(".text.func_001DAB00")))
void func_001DAB00(Poker *self)
{
    switch (self->phase) {
    case 0:
        self->timer = POKER_STEP_WAIT;
        self->phase++;
        break;
    case 1:
        if (DecCount(&self->timer)) {
            long f = (unsigned int)self->flags;
            long rigged =
                f >> 4 & 1; /* Poker.flags bit 4: the double-up card is chosen, not drawn */

            if (rigged) {
                unsigned short rank = self->hand[0]->obj->rank;
                unsigned short id;
                BlackJackCard *card;

                if (self->cursorOn) {
                    id = Casino_randRange(self, 0, POKER_SUIT_NUM - 1) * POKER_RANK_NUM
                       + Casino_randRange(self, 1, rank - 1);
                } else {
                    id = Casino_randRange(self, 0, POKER_SUIT_NUM - 1) * POKER_RANK_NUM
                       + Casino_randRange(self, rank + 1, POKER_RANK_NUM - 1);
                }
                card = &self->deck[id];
                self->hand[1] = card;
                card->flags &= ~1;
            } else {
                func_001DBE18(self, &self->hand[1]);
            }
            func_001D6EC8(self->hand[1], 0);
            self->hand[1]->obj->flags |= BLACKJACK_CARD_FACE_DOWN;
            self->hand[1]->obj->vtbl[14].pfn(
                (char *)self->hand[1]->obj + self->hand[1]->obj->vtbl[14].delta, &D_00568160.x);
            self->phase++;
        }
        break;
    case 2:
        self->hand[1]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, self->hand[1]->obj, 0, 0, 0, 0);
        self->unk302C = POKER_DEAL_FRAMES;
        self->phase++;
        break;
    case 3: {
        float t = (POKER_DEAL_FRAMES - (float)self->unk302C) / POKER_DEAL_FRAMES;
        float x = t * (D_005681C0[1].x - D_00568160.x) + D_00568160.x;
        float y = t * (D_005681C0[1].y - D_00568160.y) + D_00568160.y;

        self->hand[1]->obj->pos[0] = x;
        self->hand[1]->obj->pos[1] = y;
        if (self->unk302C == 0) {
            self->timer = POKER_STEP_WAIT;
            self->phase++;
        } else {
            self->unk302C--;
        }
        break;
    }
    case 4:
        if (DecCount(&self->timer)) {
            func_001D6DD0(self->hand[1], 1);
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 1, self->hand[1]->obj, 0, 0, 0, 0);
            self->phase++;
        }
        break;
    case 5: {
        long f = (unsigned int)self->hand[1]->flags;
        long shown = f >> 3 & 1;

        if (shown) {
            SetField_56_1DEBE8(self, 6);
            self->phase = 0;
            self->state = POKER_STATE_DOUBLE;
        }
        break;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001DAB00);
#endif
