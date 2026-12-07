/** Script_Cmd_SetLight @ 0x800A117C (GAME.OVL) [confirmed]
 * Command 12 (6 args): first time (object without +0x20 bit 4) Fx_CreateSun(type arg5<=1, object position, size
 * arg1, color 0xBBGGRR arg2, arg3, flag 2 if arg4, object); then updates +0x364/+0x366 and Light_SetColor on
 * lights 0..2 (0x8005bbc0). 107 uses/42 files.
 */
#include "common.h"

extern s32 Light_SetColor(s32, s32, s32, s32);
extern s32 Fx_CreateSun(u32, void *, s32, u32, s32, s32, void *);
extern void *D_8005BBC0[];

s32 Script_Cmd_SetLight(s32 ctx, s32 *args) {
    s32 i;
    void *obj;
    s32 arg1;
    u32 color;
    s32 arg3;
    s32 arg4;
    u32 mode;
    u32 g;
    u32 b;
    void **slot;
    void *light;
    u8 flags;

    obj = (void *) *args;
    args++;
    arg1 = *args;
    args++;
    color = *args;
    args++;
    arg3 = *args;
    args++;
    mode = args[1];
    arg4 = *args;
    if (mode >= 2) {
        mode = 1;
    }
    if (arg4 != 0) {
        arg4 = 2;
    }
    i = 0;
    if (((u8 *)obj)[0x20] & 4) {
        g = color >> 8;
        b = color >> 16;
        slot = D_8005BBC0;
        do {
            light = *slot;
            if (*(s32 *)((u8 *)light + 0x360) == (s32) obj) {
                *(s16 *)((u8 *)light + 0x364) = arg3;
                *(s16 *)((u8 *)*slot + 0x366) = arg4;
                Light_SetColor(i, color & 0xFF, g & 0xFF, b & 0xFF);
            }
            i++;
            slot++;
        } while (i < 3);
        return 1;
    }
    Fx_CreateSun(mode, (u8 *)obj + 8, arg1, color, arg3, arg4, obj);
    flags = ((u8 *)obj)[0x20] | 4;
    ((u8 *)obj)[0x20] = flags;
    if (flags & 1) {
        ((u8 *)obj)[0x20] = (u8)(flags ^ 1);
    }
    return 1;
}
