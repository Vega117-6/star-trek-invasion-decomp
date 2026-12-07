/** Borg_InitBeamPhase @ 0x8010715C (GAME.OVL) [confirmed]
 * Sets speed 801206B2=-10, timer 801206B6=90, state 801206B4=0, spheres 801206CA=0, 8011FDB8=0 and pod vectors
 * 80120650 = (0,0,0xA000); called from driver 80107BBC (jal 80107CC4).
 */
#include "common.h"

extern s16 D_801206CA[]; extern s16 D_801206B2; extern s16 D_801206B4; extern s16 D_801206B6; extern s32 D_801206C4; extern s32 D_8011FDB8; extern s32 D_80120650; extern s32 D_80120654; extern s32 D_80120658;
void Borg_InitBeamPhase(void) {
    s32 *entry; s32 offset; s32 count; s32 fill; s32 flags;
    count = 0; fill = 0xA000; flags = D_801206C4; offset = 0;
    D_801206CA[0] = 0;
    entry = (s32 *) ((u8 *) D_801206CA - 0x92A);
    D_801206B2 = -0xA; D_801206B6 = 0x5A; D_801206B4 = 0; D_8011FDB8 = 0; D_801206C4 = flags & ~1;
    do {
        if (*entry != 0) {
            *(s32 *) ((u8 *) &D_80120650 + offset) = 0;
            *(s32 *) ((u8 *) &D_80120654 + offset) = 0;
            *(s32 *) ((u8 *) &D_80120658 + offset) = fill;
        }
        offset += 0x10; count += 1; entry = entry + 1;
    } while (count < 6);
}
