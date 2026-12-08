#include "common.h"
/** Hud_DrawRect @ 0x800F1D70 (GAME.OVL) [confirmed]
 * Wrapper of 0x800F1DAC that passes the vertices (0,0),(w,0),(0,h),(w,h): filled rectangle with color, x, y, w,
 * h and semi-transparency flag.
 */

extern void Hud_DrawQuadF4(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void Hud_DrawRect(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    Hud_DrawQuadF4(a0, a1, a2, a3, 0, 0, a4, a3, a4, a5);
}
