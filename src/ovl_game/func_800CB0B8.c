#include "common.h"
/** Versus_ScoreKill @ 0x800CB0B8 (GAME.OVL) [confirmed]
 * Read: if versus and hp<=0 and the ship has flag 0x60000 calls Versus_AddKill with +1 (killed by a player) or
 * -1 (suicide/unknown); called by collisions and weapons.
 */

typedef struct Ship {
    u8 pad0[0x3C];
    s32 hull;
    u8 pad40[0xFC - 0x40];
    s32 flags;
} Ship;

extern void Versus_AddKill(s32 team, s16 delta);
extern s16 D_8011DAF6;

void Versus_ScoreKill(Ship *victim, Ship *killer) {
    s32 mask;
    s32 flags;
    s16 team;
    s32 bad;
    s16 delta;

    if (D_8011DAF6 != 0 && victim->hull <= 0) {
        mask = 0x60000;
        flags = victim->flags;
        if (flags & mask) {
            bad = flags & 0x20000; bad = bad == 0; team = bad;
            if (killer == NULL) goto neg;
            if (victim == killer) goto neg;
            bad = killer->flags & mask;
            if (!(bad)) {
            neg:
                delta = -1;
                flags = 0;
            } else {
                delta = 1;
            }
            Versus_AddKill(team, delta);
        }
    }
}
