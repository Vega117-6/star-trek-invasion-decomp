/** Mission_GetRefKind @ 0x80096970 (GAME.OVL) [guessed]
 * Classifies a pointer: 0 object (8011C2DC, 0x24), 1 group (8011C2E4, 0x14), 2 composite (8011C288, 0xC), 0xFFFF
 * other (= a path segment). Only caller Cutscene_Start (distinguishes path from fixed camera). A more generic
 * name is proposed.
 */
#include "common.h"

extern u16 D_8011C284;
extern u32 D_8011C288;
extern u16 D_8011C2D6;
extern u32 D_8011C2DC;
extern u16 D_8011C2E0;
extern u32 D_8011C2E4;

s32 Mission_GetRefKind(u32 arg0) {
    if (arg0 < D_8011C2DC || D_8011C2DC + D_8011C2D6 * 0x24 < arg0) {
        if (arg0 >= D_8011C2E4 && D_8011C2E4 + D_8011C2E0 * 0x14 >= arg0) {
            return 1;
        }
        if (arg0 >= D_8011C288 && D_8011C288 + D_8011C284 * 0xC >= arg0) {
            return 2;
        }
        return 0xFFFF;
    }
    return 0;
}
