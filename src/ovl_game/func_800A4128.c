/** Script_Cmd_FadeSkyBrightness @ 0x800A4128 (GAME.OVL) [confirmed]
 * Cmd 96, 3 args: 0x8005fa80=1, level 0x8005fa7c=(0x1000-a0*16)<<8, step 0x8005fa78=(a0-a1)*16*256/(a2*30),
 * duration 0x8005fa82=a2*30; Sky_Draw (0x8002e998) uses brightness >>8. 1 use (MISS13A: 255,120,400).
 */
#include "common.h"

extern s32 D_8005FA78;
extern s32 D_8005FA7C;
extern s16 D_8005FA80;
extern s16 D_8005FA82;

s32 Script_Cmd_FadeSkyBrightness(s32 arg0, s32 *arg1) {
    s32 level;
    s32 fadeStart;
    s32 fadeEnd;
    s32 fadeSpeed;
    s32 q;

    level = arg1[0];
    fadeStart = level * 0x10;
    arg1++;
    fadeEnd = arg1[0] * 0x10;
    fadeSpeed = arg1[1] * 0x1E;
    q = ((fadeStart - fadeEnd) << 8) / fadeSpeed;
    do {
        D_8005FA80 = 1;
    } while (0);
    level = 0x1000 - fadeStart;
    D_8005FA7C = level << 8;
    D_8005FA82 = fadeSpeed;
    D_8005FA78 = q;
    return 1;
}
