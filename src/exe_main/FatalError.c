#include "common.h"
/** FatalError @ 0x8003D5F0 (SLUS_009.24) [confirmed]
 * printf 'Fatal error: %s', red 320x240 screen (DRAWENV r0=0x80).
 */

s32 SetSp(s32);
s32 printf(void *, ...);
void DrawSync(s32);
void PutDrawEnv(void *);
void PutDispEnv(void *);
void SetDefDrawEnv(void *, s32, s32, s32, s32);
void SetDefDispEnv(void *, s32, s32, s32, s32);
void SetDispMask(s32);

extern s8 D_8001898C[];
s32 D_80056C28;
s32 D_80056C2C;

void FatalError(s32 arg0) {
    s32 drawEnv[24];
    s32 dispEnv[6];
    u8 *b;

    D_80056C28 = SetSp(D_80056C2C);
    printf(D_8001898C, arg0);
    SetSp(D_80056C28);
    SetDefDrawEnv(drawEnv, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(dispEnv, 0, 0, 0x140, 0xF0);
    b = (u8 *)drawEnv;
    b[0x18] = 1;
    b[0x19] = 0x80;
    b[0x1A] = 0;
    b[0x1B] = 0;
    DrawSync(0);
    PutDrawEnv(drawEnv);
    PutDispEnv(dispEnv);
    SetDispMask(1);
}
