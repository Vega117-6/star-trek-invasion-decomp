/** Hud_StepAlertPulse @ 0x800F2DE0 (GAME.OVL) [confirmed]
 * Makes the global color 8011E5F8/E5F0/E5EC pulse in steps of 1/16 between the base color read from
 * param_1+0x4E..0x50 (in the caller, the HUD color table 80119360, not the ship) and 0xFF, direction in
 * 8011E604; only caller Hud_DrawShipDamage with hull below 1/4.
 */
#include "common.h"

extern s32 D_8011E5EC;
extern s32 D_8011E5F0;
extern s32 D_8011E5F8;
extern u8 D_8011E604;

void Hud_StepAlertPulse(u8 *base, s32 *outR, s32 *outG, s32 *outB) {
    if (D_8011E604 != 0) {
        D_8011E5F8 = D_8011E5F8 + ((0xFF - base[0x4E]) >> 4);
        D_8011E5F0 = D_8011E5F0 + ((0xFF - base[0x4F]) >> 4);
        D_8011E5EC = D_8011E5EC + ((0xFF - base[0x50]) >> 4);
        if (D_8011E5F8 >= 0xFF) {
            D_8011E5F8 = 0xFF;
            D_8011E5F0 = 0xFF;
            D_8011E5EC = 0xFF;
            D_8011E604 = 0;
        }
    } else {
        D_8011E5F8 = D_8011E5F8 + ((base[0x4E] - 0xFF) >> 4);
        D_8011E5F0 = D_8011E5F0 + ((base[0x4F] - 0xFF) >> 4);
        D_8011E5EC = D_8011E5EC + ((base[0x50] - 0xFF) >> 4);
        if (D_8011E5F8 < 0x9C) {
            D_8011E5F8 = base[0x4E];
            D_8011E5F0 = base[0x4F];
            D_8011E5EC = base[0x50];
            D_8011E604 = 1;
        }
    }
    *outR = D_8011E5F8;
    *outG = D_8011E5F0;
    *outB = D_8011E5EC;
}
