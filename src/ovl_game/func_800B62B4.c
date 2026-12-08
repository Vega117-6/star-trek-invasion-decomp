#include "common.h"
/** Gfx_UpdateFreePrimSpace @ 0x800B62B4 (GAME.OVL) [confirmed]
 * Sole caller Game_Main: 80059068 = (80056b18 - (*(8005c468+0x74)&0xffffff))>>10, free primitive space in KiB;
 * 800d6728 draws only if > 0x50 and 80086224 compares it with (8005c47c>>10).
 */

typedef struct {
    u8 pad[0x74];
    s32 primBase;
} PrimBuffer;

extern s32 D_80056B18;
extern s32 D_80059068[];
extern PrimBuffer *D_8005C468;

void Gfx_UpdateFreePrimSpace(void) {
    s32 top = D_80056B18;
    D_80059068[0] = top;
    D_80059068[0] = (top - (D_8005C468->primBase & 0xFFFFFF)) >> 10;
}
