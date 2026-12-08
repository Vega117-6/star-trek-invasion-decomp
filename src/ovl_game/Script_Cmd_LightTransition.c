#include "common.h"
/** Script_Cmd_LightTransition @ 0x800A3C08 (GAME.OVL) [confirmed]
 * Cmd 90, 6 args: Gfx_StartLightTransition(light a0-1 (min 0), position of object a1, position of object a2, a3
 * colour, a4 colour, a5*30). 2 uses in MISS13A (light 1, SUN YELLOW/NAV_SUN_POINT).
 */

/* Script command: starts the light transition between two objects. */
extern s32 Gfx_StartLightTransition(s32, void *, void *, s32, s32, s32);
extern void Math_CopyVector(void *, void *);

s32 Script_Cmd_LightTransition(void *ctx, s32 *args) {
    s32 count;
    void *from;
    void *to;
    s32 speed;
    s32 flags;
    s32 frames;
    s32 lightA[3];
    s32 lightB[3];
    void *src;

    count = *args;
    args++;
    from = (void *)*args;
    args++;
    to = (void *)*args;
    args++;
    speed = *args;
    args++;
    flags = *args;
    frames = args[1];

    count = count - 1;
    if (count > 0) {
    } else {
        count = 0;
    }
    src = *(void **)((u8 *)from + 0x1C);
    if (src != NULL) {
        Math_CopyVector((u8 *)src + 0x14, lightA);
    } else {
        Math_CopyVector((u8 *)from + 8, lightA);
    }
    src = *(void **)((u8 *)to + 0x1C);
    if (src != NULL) {
        Math_CopyVector((u8 *)src + 0x14, lightB);
    } else {
        Math_CopyVector((u8 *)to + 8, lightB);
    }
    Gfx_StartLightTransition(count, lightA, lightB, speed, flags, frames * 30);
    return 1;
}
