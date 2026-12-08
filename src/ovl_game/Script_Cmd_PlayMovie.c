#include "common.h"
/** Script_Cmd_PlayMovie @ 0x800A3260 (GAME.OVL) [confirmed]
 * Cmd 61, 3 args: if 0x80058e06==0 sets 0x80058dfc/dfe (0x17/0x13 or 0x1c/0x3e with 0x80059046) and
 * Movie_Request(a0+0x19e); a1 and a2 are not used by the code (always 38/19 except one use). 84 uses in 28 DSMs.
 */

extern s32 Movie_Request(s32);
extern s16 D_80058DFC;
extern s16 D_80058DFE;
extern s16 D_80058E06;
extern s16 D_80059046;

/* Identical to the target only with maspsx: Script_Cmd_PlayMovie must be removed from gas-functions.txt. */
s32 Script_Cmd_PlayMovie(s32 arg0, s32 *arg1) {
    s32 id = *arg1;
    if (D_80058E06 == 0) {
        id += 0x19E;
        if (D_80059046 != 0) { D_80058DFC = 0x1C; D_80058DFE = 0x3E; }
        else { D_80058DFC = 0x17; D_80058DFE = 0x13; }
        Movie_Request(id);
    }
    return 1;
}
