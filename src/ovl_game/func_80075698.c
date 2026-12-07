/** Proj_RegisterIncoming @ 0x80075698 (GAME.OVL) [confirmed]
 * Read: same player selection as Unregister; if counter 8011a4d8[i] < 0x1c adds the projectile to
 * 8011a4e0[n*2+i] (max 28).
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

void Proj_RegisterIncoming(Projectile *proj) {
    s32 slot;
    s32 count;

    slot = -1;
    if (proj->flags & 0x40) {
        if (proj->owner == (void *)D_80115ED4) {
            slot = 0;
        } else if (proj->owner == (void *)D_80115ED8 && D_80058DCA == 2) {
            slot = 1;
        }
    }
    if (slot >= 0) {
        count = D_8011A4D8[slot];
        if (count < 0x1C) {
            *(Projectile **)(D_8011A4E0 + (slot * 4) + (count * 8)) = proj;
            D_8011A4D8[slot] += 1;
        }
    }
}
