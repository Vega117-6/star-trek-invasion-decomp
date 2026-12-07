/** Hud_StartProgressCounter @ 0x80092C88 (GAME.OVL) [confirmed]
 * Only caller Script_Cmd_ShowProgressCounter 800a4564: saves 8005903c = object, update Hud_DrawProgressCounter,
 * total +0x54, position +0x58/+0x5c, source +0x60 (1 = *(8011c294)+4 cleared, otherwise 80059040 cleared).
 */
#include "common.h"

void *Obj_Create(s32, s32, s32, s32, s32);
extern void * volatile D_8005903C;
extern void *D_8011C294;
extern s16 D_80059040;
extern void Hud_DrawProgressCounter(void);

void Hud_StartProgressCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_8005903C = Obj_Create(0, 0, 0, 0, 1);
    *(void **)((u8 *)D_8005903C + 0x48) = Hud_DrawProgressCounter;
    *(s32 *)((u8 *)D_8005903C + 0x54) = arg0;
    *(s32 *)((u8 *)D_8005903C + 0x58) = arg1;
    *(s32 *)((u8 *)D_8005903C + 0x5C) = arg2;
    *(s32 *)((u8 *)D_8005903C + 0x60) = arg3;
    if (arg3 == 1) {
        *(s32 *)((u8 *)D_8011C294 + 4) = 0;
        return;
    }
    D_80059040 = 0;
}
