/** Script_Cmd_SetCheckpoint @ 0x800A4E98 (GAME.OVL) [confirmed]
 * 1 arg (n 1..5): mask 0x801168e8 |= 1<<(n-1) and saves the mission time 0x800569c0 in 0x801168ec; no reset in
 * the decompiled code. 8 uses (MISS1 Section1-5Completed, MISS1A).
 */
#include "common.h"

extern s32 D_800569C0;
extern s32 D_801168E8;
extern s32 D_801168EC;

s32 Script_Cmd_SetCheckpoint(void *ctx, s32 *args) {
    s32 bit = *args;
    s32 flags = D_801168E8;
    s32 cp = D_800569C0;
    D_801168E8 = flags | (1 << (bit - 1));
    D_801168EC = cp;
    return 1;
}
