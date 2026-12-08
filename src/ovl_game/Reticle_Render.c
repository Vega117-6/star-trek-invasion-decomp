#include "common.h"
/** Reticle_Render @ 0x800F41FC (GAME.OVL) [confirmed]
 * Called per viewport from Game_Main: exits if 80058DD2, 80058E14[view], 8011C36C, 80058DCE or 8011C53A are non-
 * zero, otherwise on context 0x8011E650+view*200 calls ValidateTarget, CrosshairAndPointer, UpdateTargetMarker
 * (only with target +0x18), DrawLeadIndicator, DrawWeaponCharge.
 */

extern void Reticle_DrawCrosshairAndPointer(void *slot);
extern void Reticle_DrawLeadIndicator(void *slot);
extern void Reticle_DrawWeaponCharge(void *slot);
extern void Reticle_UpdateTargetMarker(void *slot);
extern void Reticle_ValidateTarget(void *slot, s32 index);
extern s16 D_80058DCC;
extern s16 D_80058DCE;
extern s16 D_80058DD2[];
extern s16 D_80058E0C;
extern s16 D_8011C36C[];
extern s16 D_8011C53A;
extern u8 D_8011E650[];
extern u8 *D_80058C98;

void Reticle_Render(void) {
    u8 *slot;

    if (D_80058DD2[0] == 0 && *(s16 *) ((u8 *) D_80058DD2 + D_80058DCC * 2 + 0x42) == 0 && D_8011C36C[0] == 0 && D_80058DCE == 0 && D_8011C53A == 0) {
        slot = D_8011E650 + D_80058DCC * 0xC8;
        *(s32 *) (slot + 0xC4) = 1;
        Reticle_ValidateTarget(slot, D_80058DCC * 2);
        if (*(s16 *) (D_80058C98 + 0x9A) == 0) {
            if (D_8011C36C[0] == 0) {
                if (D_80058E0C == 0) {
                    Reticle_DrawCrosshairAndPointer(slot);
                    if (*(s32 *) (slot + 0x18) != 0) {
                        Reticle_UpdateTargetMarker(slot);
                    }
                    Reticle_DrawLeadIndicator(slot);
                    Reticle_DrawWeaponCharge(slot);
                }
            }
        }
        if (D_8011C36C[0] != 0) {
            *(s32 *) (slot + 0xB0) = 0;
        }
    }
}
