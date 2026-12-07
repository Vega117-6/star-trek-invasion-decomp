/** Hud_Init @ 0x800EF3AC (GAME.OVL) [confirmed]
 * Writes the initial HUD values (alarm colors 8011E5F8=0x9B,E5FC=0xA2,E600=0x49, 8011E604=1, 8011E645=100, color
 * 8011E5F4=0x923850), calls Hud_ResetWeaponListFade and sets 8011E56A=1; only caller Game_Main.
 */
#include "common.h"

extern u8 D_8011E645;
extern s32 D_8011E5F8;
extern s32 D_8011E60C;
extern s32 D_8011E600;
extern s32 D_8011E5FC;
extern s32 D_8011E628;
extern s32 D_8011E624;
extern s32 D_8011E620;
extern s16 D_8011D5C0;
extern s16 D_8011D5C2;
extern s32 D_8011E5AC;
extern s8 D_8011E604;
extern s8 D_8011E5B4;
extern s32 D_8011E5F0;
extern s32 D_8011E5EC;
extern s8 D_8011E644;
extern s8 D_8011E568;
extern s8 D_8011E569;
extern s8 D_8011E5E8;
extern s8 D_8011E5A4;
extern s8 D_8011E5C8;
extern s32 D_8011E618;
extern s32 D_8011E614;
extern s32 D_8011E610;
extern s8 D_8011E62C;
extern s8 D_8011E62D;
extern s8 D_8011E648;
extern s8 D_8011E649;
extern s32 D_8011E5F4;
extern u8 D_8011E56A;

void Hud_ResetWeaponListFade(void);

void Hud_Init(void) {
    u8 one = 1;

    D_8011E604 = one;
    D_8011E5B4 = one;
    D_8011E645 = 0xFF;
    D_8011E5F8 = 0x9B;
    D_8011E60C = 0x3F;
    D_8011E600 = 0x49;
    D_8011E5FC = 0xA2;
    D_8011E628 = 0x80;
    D_8011E624 = 0x80;
    D_8011E620 = 0x80;
    D_8011E645 = 0x64;
    D_8011D5C0 = 0x30;
    D_8011D5C2 = 0x14;
    D_8011E5AC = -1;
    D_8011E5F0 = 0;
    D_8011E5EC = 0;
    D_8011E644 = 0;
    D_8011E568 = 0;
    D_8011E569 = 0;
    D_8011E5E8 = 0;
    D_8011E5A4 = 0;
    D_8011E5C8 = 0;
    D_8011E618 = 0xE6;
    D_8011E614 = 0;
    D_8011E610 = 0;
    D_8011E62C = 0;
    D_8011E62D = 0;
    D_8011E648 = 0;
    D_8011E649 = 0;
    Hud_ResetWeaponListFade();
    D_8011E5F4 = 0x923850;
    D_8011E56A = one;
}
