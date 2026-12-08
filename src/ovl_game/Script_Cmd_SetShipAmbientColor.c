#include "common.h"
/** Script_Cmd_SetShipAmbientColor @ 0x800A22AC (GAME.OVL) [confirmed]
 * Native command 35 (4 args): sets model+0xC0=1 and +0xC2/C4/C6 = R,G,B, which Obj_RenderAll 0x8003138c passes
 * to SetBackColor before drawing the ship.
 */

extern s32 Ai_IsPlacedObjectAlive(void *, s32 *);

s32 Script_Cmd_SetShipAmbientColor(s32 arg0, s32 *args) {
    u8 *obj;
    u8 **light;
    s32 red;
    s32 green;
    s32 blue;

    obj = (u8 *)*args;
    args++;
    red = *args;
    args++;
    green = *args;
    blue = args[1];
    if (Ai_IsPlacedObjectAlive(obj, args) != 0) {
        light = *(u8 ***)(obj + 0x1C);
        *(s16 *)(*light + 0xC0) = 1;
        *(s16 *)(*light + 0xC2) = (s16)red;
        *(s16 *)(*light + 0xC4) = (s16)green;
        *(s16 *)(*light + 0xC6) = (s16)blue;
    }
    return 1;
}
