#include "common.h"
/** Script_InitProximityWatches @ 0x800AD384 (GAME.OVL) [confirmed]
 * (count): allocates 0x80058cb0 with 16 bytes per pair, clears the active flag +0xe and sets timer +0xc=1, then
 * fills it with Script_BuildProximityWatches; Game_Main. Entry: +0 object A, +4 B, +8 threshold, +0xc timer u16,
 * +0xe active, +0xf event code.
 */

extern s16 D_80058DC8;
extern s32 D_80058CB0;
extern void *Mem_Alloc(s32);
extern void Script_BuildProximityWatches(s32);

void Script_InitProximityWatches(s32 arg0) {
    s32 unused[2];
    s32 i;
    s32 one;
    u8 *p;

    D_80058DC8 = arg0;
    D_80058CB0 = (s32)Mem_Alloc(arg0 << 4);
    if (arg0 > 0) {
        i = 0;
        one = 1;
        p = (u8 *)D_80058CB0 + 0xC;
        do {
            p[2] = 0;
            *(s16 *)p = one;
            p += 0x10;
            i++;
        } while (i < arg0);
    }
    Script_BuildProximityWatches(D_80058CB0);
}
