/** Script_Cmd_BlendNebula @ 0x800A1DD4 (GAME.OVL) [confirmed]
 * Command 25 (2 args): Nebula_LoadBlended(name, arg1*30): loads \NEBULA\<name>0/1/2.TGA and blends them over
 * arg1 seconds (buffer 0xb588 in 8005d900); then 80058dd4=1. 4 uses (miss11, miss13a, miss5, miss7).
 */
#include "common.h"

void Nebula_LoadBlended(s32 id, s32 frames);
extern s16 D_80058DD4;
s32 Script_Cmd_BlendNebula(void *ctx, s32 *args) {
    s32 a;
    s32 b;
    a = *args;
    args++;
    b = *args;
    Nebula_LoadBlended(a, b * 30);
    D_80058DD4 = 1;
    return 1;
}
