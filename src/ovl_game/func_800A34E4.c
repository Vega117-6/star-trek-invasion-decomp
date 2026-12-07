/** Script_Cmd_SetWarpGateParams @ 0x800A34E4 (GAME.OVL) [confirmed]
 * Cmd 67, 6 args: warp gate globals 0x8011e860 (a0<<8), e868 (a1), e86c (a2<<8), e870 (a3), e864/e86e copy the
 * value if a1/a3==0; block 0x8011e800: +0xc8=a5, +0xc0=a4<<8, +0xc4 copies if a5==0. 15 uses in 3 DSMs (MISS12).
 */
#include "common.h"

typedef struct { u8 pad0[0xC0]; s32 c0; s32 c4; volatile s32 c8; } Warp;
extern Warp *volatile D_8011E800;
extern s32 D_8011E860;
extern s32 D_8011E864;
extern s16 D_8011E868;
extern s16 D_8011E86C;
extern s16 D_8011E86E;
extern s16 D_8011E870;
s32 Script_Cmd_SetWarpGateParams(s32 arg0, s32 *arg1) {
    s32 v1; s32 v0; s32 a0; s32 a3; s32 a2; s32 a1;
    v1 = *arg1; arg1++;
    v0 = *arg1; arg1++;
    a0 = *arg1; arg1++;
    a3 = *arg1; arg1++;
    a2 = *arg1;
    a1 = arg1[1];
    v1 <<= 8;
    D_8011E868 = (s16)v0;
    D_8011E860 = v1;
    if (v0 == 0) {
        D_8011E864 = v1;
    }
    a0 <<= 8;
    D_8011E870 = (s16)a3;
    D_8011E86C = (s16)a0;
    if (a3 == 0) {
        D_8011E86E = (s16)a0;
    }
    D_8011E800->c8 = a1;
    a2 <<= 8;
    D_8011E800->c0 = a2;
    if (a1 == 0) {
        Warp *w = D_8011E800;
        w->c4 = w->c0;
    }
    return 1;
}
