/** Script_Cmd_SetPlayerEnergy @ 0x800A3ACC (GAME.OVL) [confirmed]
 * Cmd 82, 4 args: for each player (0x80058dca) energy 0x8005bec8=a0<<8, shields 0x8005becc=a2<<8, weapons
 * 0x8005bed0=a1<<8 (step 0x1c0) and 0x80059028=a3<<8. 1 use (MISS10B StartUp: 0,255,255,255).
 */
#include "common.h"

extern s16 D_80058DCA[];
extern u8 D_8005BEC8[];
extern u8 D_8005BECC[];
extern u8 D_8005BED0[];
extern s32 D_80059028;

s32 Script_Cmd_SetPlayerEnergy(void *ctx, s32 *args) {
    s32 a, b, c, d, i, off;
    a = *args++;
    b = *args++;
    c = args[0];
    d = args[1];
    for (i = 0; i < D_80058DCA[0]; i++) {
        off = i * 0x1C0;
        *(s32 *)(D_8005BEC8 + off) = a << 8;
        *(s32 *)(D_8005BED0 + off) = b << 8;
        *(s32 *)(D_8005BECC + off) = c << 8;
    }
    D_80059028 = d << 8;
    return 1;
}
