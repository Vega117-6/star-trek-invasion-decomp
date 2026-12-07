/** Proj_UnregisterIncoming @ 0x80075588 (GAME.OVL) [confirmed]
 * Read: if flag +8&0x40 and target +0x74 == 80115ed4 (player 0) or 80115ed8 (player 1, only with
 * DAT_80058dca==2), removes the projectile from array 8011a4e0 (stride 8, interleaved player index) by swapping
 * with the last one.
 */
#include "common.h"

typedef struct Projectile {
    u8 pad00[8];
    u16 flags;               /* 0x08 */
    u8 pad0A[0x6A];
    void *owner;             /* 0x74 */
} Projectile;

extern s32 D_80115ED4;
extern s32 D_80115ED8;
extern s16 D_80058DCA;
extern s32 D_8011A4D8[];
extern u8 D_8011A4E0[];

void Proj_UnregisterIncoming(Projectile *proj) {
    s32 slot;
    s32 i;
    s32 last;
    s32 e;

    slot = -1;
    if (proj->flags & 0x40) {
        if (proj->owner == (void *)D_80115ED4) {
            slot = 0;
        } else if (proj->owner == (void *)D_80115ED8 && D_80058DCA == 2) {
            slot = 1;
        }
    }
    if (slot >= 0) {
        for (i = 0; i < D_8011A4D8[slot]; i++) {
            e = (slot * 4) + (i * 8);
            if (*(Projectile **)(D_8011A4E0 + e) == proj) {
                last = (slot * 4) + ((D_8011A4D8[slot] - 1) * 8);
                *(Projectile **)(D_8011A4E0 + e) = *(Projectile **)(D_8011A4E0 + last);
                D_8011A4D8[slot] -= 1;
            }
        }
    }
}
