#include "common.h"
/** Versus_AddKill @ 0x800CB148 (GAME.OVL) [confirmed]
 * Read: assigns +1 to the opposing player (or -1 to the player itself if positive), updates
 * 0x8011DB08/0x8011DAEA and the faster tag (0x8005BE54), bit 0x100 to avoid double counting.
 */

typedef struct VersusStats {
    s16 kills;
    u16 pad2;
    s32 best;
    u8 rest[0x1B8];
} VersusStats;
typedef struct VersusCount {
    u16 total;
    u8 pad2[8];
    u16 timer;
    s16 active;
    u8 pad0E[0x10];
    u16 per[2];
} VersusCount;

extern VersusStats D_8005BE50[];
extern u8 *g_PlayerShips;
extern u8 *D_80115ED8;
extern VersusCount D_8011DAEA;

void Versus_AddKill(s32 side, s32 delta) {
    u8 *ship;
    s32 flags;
    s32 other;
    s16 t;

    if (D_8011DAEA.active != 0) {
        if (side == 0) {
            ship = g_PlayerShips;
        } else {
            ship = D_80115ED8;
        }
        flags = *(s32 *)(ship + 0x104);
        if (!(flags & 0x100)) {
            *(s32 *)(ship + 0x104) = flags | 0x100;
            other = (side + 1) & 1;
            if (delta > 0) {
                D_8005BE50[other].kills++;
                D_8011DAEA.per[other]++;
                t = (s16)D_8011DAEA.timer / 30;
                D_8011DAEA.total++;
                if (t < D_8005BE50[other].best) {
                    D_8005BE50[other].best = t;
                }
            } else if (delta < 0) {
                if (D_8005BE50[side].kills > 0) {
                    D_8005BE50[side].kills--;
                    D_8011DAEA.total--;
                    D_8011DAEA.per[side]--;
                }
            }
        }
    }
}
