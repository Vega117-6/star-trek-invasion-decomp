/** Fx_InitExplosions @ 0x80109DA8 (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: Mem_Alloc(0x2A0) = 7 explosions of 0x60 bytes at 0x80121174; for each +0 life = 0, +2
 * sprite count = 5, +0x48 = Mem_Alloc(0x50) (5 sprites of 0x10 bytes); then Fx_ResetShipChunks (static debris
 * pool).
 */
#include "common.h"

s32 Mem_Alloc(s32);
void Fx_ResetBreakupChunks(void);
extern s32 D_80121174;

void Fx_InitExplosions(void) {
    s32 i;
    s32 off;
    s16 kind;
    s16 *entry;

    D_80121174 = Mem_Alloc(0x2A0);
    i = 0;
    kind = 5;
    off = 0;
    do {
        entry = (s16 *)(off + D_80121174);
        entry[0] = 0;
        entry[1] = kind;
        i += 1;
        *(s32 *)(off + D_80121174 + 0x48) = Mem_Alloc(0x50);
        off += 0x60;
    } while (i < 7);
    Fx_ResetBreakupChunks();
}
