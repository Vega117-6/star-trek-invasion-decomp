/** Borg_InitSpinPhase @ 0x80107208 (GAME.OVL) [confirmed]
 * Sets timer 801206B6=0x1C2, speed 801206B2=0, color 801206C0=0, 8011FDB8=0 and pod radius 0xA000; called from
 * driver 80107BBC (jal 80107CF4).
 */
#include "common.h"

extern s16 D_801206CA[];
extern s16 D_801206B2; extern s16 D_801206B6; extern s32 D_801206C0; extern s32 D_8011FDB8; extern s32 D_80120650; extern s32 D_80120654; extern s32 D_80120658;
void Borg_InitSpinPhase(void) {
    s32 *entry; s32 offset; s32 count; s32 fill; s16 *p;
    count = 0; fill = 0xA000; offset = 0;
    D_801206CA[0] = 0;
    entry = (s32 *) ((u8 *) D_801206CA - 0x92A);
    D_801206B2 = 0; D_801206B6 = 0x1C2; D_801206C0 = 0; D_8011FDB8 = 0;
    do {
        if (*entry != 0) {
            *(s32 *) ((u8 *) &D_80120650 + offset) = 0;
            *(s32 *) ((u8 *) &D_80120654 + offset) = 0;
            *(s32 *) ((u8 *) &D_80120658 + offset) = fill;
        }
        offset += 0x10; count += 1; entry = entry + 1;
    } while (count < 6);
}
