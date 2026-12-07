/** Mission_ResetState @ 0x80097200 (GAME.OVL) [confirmed]
 * Game_Main, before Mission_LoadModels (line 127): clears the model cache 8011c570 (0xa0 bytes = 20 entries
 * {name, model}), counter 80115fa8, state 8011c36c..8011c372 and other counters (8011c53a, 8011c542,
 * 8011b3e8..8011b434, 8011fd94, 80121188).
 */
#include "common.h"

extern s32 D_80115FA8;
extern s32 D_8011B3E8;
extern s32 D_8011B3EC;
extern s8 D_8011B420;
extern s32 D_8011B424;
extern s32 D_8011B42C;
extern s8 D_8011B434;
extern s16 D_8011C36C;
extern s16 D_8011C36E;
extern s16 D_8011C370;
extern s16 D_8011C372;
extern s16 D_8011C53A;
extern s16 D_8011C542;
extern s32 D_8011C570;
extern s32 D_8011C574;
extern s8 D_8011FD94;
extern s8 D_80121188;

void Mission_ResetState(void) {
    s32 i;

    for (i = 0; i < 0xA0; i += 8) {
        *(s32 *)((u8 *)&D_8011C570 + i) = 0;
        *(s32 *)((u8 *)&D_8011C574 + i) = 0;
    }
    D_8011C36C = 0;
    D_8011C36E = 0;
    D_8011C370 = 0;
    D_8011C372 = 0;
    D_8011C53A = 0;
    D_8011C542 = 0;
    D_80115FA8 = 0;
    D_8011B424 = 0;
    D_8011B420 = 0;
    D_8011FD94 = 0;
    D_8011B434 = 0;
    D_8011B42C = 0;
    D_80121188 = 0;
    D_8011B3E8 = 0;
    D_8011B3EC = 0;
}
