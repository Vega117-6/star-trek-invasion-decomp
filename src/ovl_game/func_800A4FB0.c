#include "common.h"
/** Script_Cmd_ShowControlSchemeText @ 0x800A4FB0 (GAME.OVL) [confirmed]
 * 5 args (text A, text B, seconds, player 0/1, x): list object 7 with Script_UpdateControlSchemeText, duration
 * arg2*30, fixed y 0x2b; B is shown if the control scheme 0x8005bd2c[player]==4, otherwise A. 6 uses (MISS1,
 * MISS1A) x=150/164.
 */

void *Obj_Create(s32, s32, s32, s32, s32);
extern void Script_UpdateControlSchemeText(void);

s32 Script_Cmd_ShowControlSchemeText(s32 arg0, s32 *arg1) {
    s32 a;
    s32 b;
    s32 c;
    u32 d;
    s32 e;
    u8 *obj;

    a = *arg1;
    arg1++;
    b = *arg1;
    arg1++;
    c = *arg1;
    arg1++;
    d = *arg1;
    e = arg1[1];
    if (d >= 2) {
        d = 1;
    }
    obj = Obj_Create(0, 0, 0, 0, 7);
    *(void **)(obj + 0x48) = Script_UpdateControlSchemeText;
    *(s32 *)(obj + 0x54) = a;
    *(s32 *)(obj + 0x58) = b;
    *(u32 *)(obj + 0x5C) = d;
    *(s32 *)(obj + 0x60) = c * 0x1E;
    *(s32 *)(obj + 0x64) = 0;
    *(s32 *)(obj + 0x68) = e;
    return 1;
}
