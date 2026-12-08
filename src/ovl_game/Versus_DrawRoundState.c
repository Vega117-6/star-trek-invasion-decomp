#include "common.h"
/** Versus_DrawRoundState @ 0x800C8EB0 (GAME.OVL) [confirmed]
 * Draw callback of Versus_Init. In viewport 0 increments the elapsed timers of state 1. The table at 0x8006CC48
 * sends states 0, 1, 2, 3 to intro, timer and score, preparation and score only. States 4, 5 and out-of-range
 * values exit.
 */

extern s16 D_80058DCC;
extern s16 D_8011DAF0;
extern u16 D_8011DAF4;
extern s32 D_8011DAFC;
void Versus_DrawRoundIntro(void);
void Versus_UpdateRoundTimer(void);
void Versus_DrawScoreOnly(void);
void Versus_DrawPrepareForBattle(void);

void Versus_DrawRoundState(void)
{
    if (D_80058DCC == 0 && D_8011DAF0 == 1) {
        D_8011DAF4++;
        D_8011DAFC++;
    }
    switch (D_8011DAF0) {
    case 0:
        Versus_DrawRoundIntro();
        break;
    case 1:
        Versus_UpdateRoundTimer();
        break;
    case 2:
        Versus_DrawScoreOnly();
        break;
    case 3:
    case 4:
    case 5:
        Versus_DrawPrepareForBattle();
        break;
    }
}
