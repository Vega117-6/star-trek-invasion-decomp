#include "common.h"
/** Script_Cmd_SetPlayerWinFlags @ 0x800A4C10 (GAME.OVL) [confirmed]
 * 2 args (player 1 wins, player 2 wins): sets 0x80059052=1 and writes 0x80059058/0x8005905a; the results screen
 * 0x80098b34-0x80098b7c reads flag[player] (0 = defeated); Mission_UpdateFriendlyFireMessage writes them
 * identically. 8 uses: DMISS4/DMISS5, always (0,1) or (1,0).
 */

/* identical to Script_Cmd_SetDustParams (matched), with its names changed by decomp.wtf */
extern s16 D_80059058;
extern s16 D_8005905A;
extern s16 D_80059052;

s32 Script_Cmd_SetPlayerWinFlags(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = args[0];
    b = args[1];
    D_80059052 = 1;
    D_80059058 = a;
    D_8005905A = b;
    return 1;
}
