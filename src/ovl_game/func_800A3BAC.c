/** Script_Cmd_SetDustParams @ 0x800A3BAC (GAME.OVL) [confirmed]
 * Cmd 88, 2 args: 0x80066f10=1, 0x80066f0c=a0, 0x80066f0e=a1, read by Stars_DrawDust (0x8003b254). 1 use
 * (MISS13A: -350, 200).
 */
#include "common.h"

extern s16 D_80066F0C;
extern s16 D_80066F0E;
extern s16 D_80066F10;

s32 Script_Cmd_SetDustParams(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = args[0];
    b = args[1];
    D_80066F10 = 1;
    D_80066F0C = a;
    D_80066F0E = b;
    return 1;
}
