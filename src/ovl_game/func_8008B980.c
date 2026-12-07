/** Mission_DestroyCountdown @ 0x8008B980 (GAME.OVL) [confirmed]
 * Installed in +0x4c of the object by Mission_StartCountdown (no direct caller); clears 80058cb8 if it matches
 * the object, then Obj_Destroy. Also called indirectly by Script_Cmd_StartCountdown with arg0=0.
 */
#include "common.h"

extern s32 D_80058CB8[];

void Obj_Destroy();

void Mission_DestroyCountdown(s32 arg0) {
    if (arg0 == D_80058CB8[0]) {
        D_80058CB8[0] = 0;
    }
    Obj_Destroy();
}
