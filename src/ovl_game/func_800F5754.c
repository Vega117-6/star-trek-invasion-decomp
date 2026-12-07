/** Reticle_ReturnLockMarkers @ 0x800F5754 (GAME.OVL) [confirmed]
 * Moves +0x7C/+0x7E toward the given point in 64 steps (counter +0x67 <0x40) and limits each step to 1/16 of the
 * screen width/height (0x8005C368/C).
 */
#include "common.h"

typedef struct LockMarker {
    u8 pad0[0x67];
    u8 count;
    u8 pad1[0x7C - 0x68];
    s16 posX;
    s16 posY;
} LockMarker;

extern u16 D_8005C368[];
extern u16 D_8005C36C[];

void Reticle_ReturnLockMarkers(LockMarker *marker, s16 *origin) {
    s16 d[2];
    s16 y;

    if (marker->count < 0x40U) {
        d[0] = ((marker->posX - origin[0]) * marker->count) >> 6;
        d[1] = ((marker->posY - origin[1]) * marker->count) >> 6;

        while (__builtin_abs(d[0]) >= ((s32)(D_8005C368[0] << 16) >> 20)) {
            d[0] >>= 1;
        }
        y = d[1];
        while (__builtin_abs(y) >= ((s32)(D_8005C36C[0] << 16) >> 20)) {
            d[1] = y >> 1;
            y = d[1];
        }
        marker->posX -= d[0];
        marker->posY -= d[1];
        marker->count++;
    }
}
