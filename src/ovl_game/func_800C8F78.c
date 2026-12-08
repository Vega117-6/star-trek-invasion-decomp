#include "common.h"
/** Versus_DrawRoundIntro @ 0x800C8F78 (GAME.OVL) [confirmed]
 * Strings 'Round' and '%s: %d' with g8011dae4; when the g8011daf2 timer expires goes to state 1 and calls
 * 800c93d0.
 */

extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern void Text_DrawCentered(u8 *, s32);
extern void Versus_ResetRound(void);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern s32 sprintf(u8 *, u8 *, ...);

extern s32 D_8004F808;
extern s16 D_80058DCC;
extern u8 D_8005BBE8[];
extern u8 D_8005BE72[];
extern u8 D_8006CC60[];
extern s16 D_8011DAE4;
extern s16 D_8011DAF0;
extern u16 D_8011DAF2;

void Versus_DrawRoundIntro(void) {
    s32 offset;
    u16 timer;

    Text_SetFont(2);
    Text_SetColor(0x8080B0);
    sprintf(D_8005BBE8, D_8006CC60, D_8004F808, D_8011DAE4);
    Text_DrawCentered(D_8005BBE8, 0x31);
    if (D_80058DCC == 0) {
        timer = D_8011DAF2 - 1;
        D_8011DAF2 = timer;
        if ((s16)timer <= 0) {
            D_8011DAF0 = 1;
            Versus_ResetRound();
            Fx_AddScreenFlash(0xF0, 0xF0, 0xF0);
            offset = 0x1C0;
            do {
                *(s16 *)(D_8005BE72 + offset) = 0;
                offset -= 0x1C0;
            } while (offset >= 0);
        }
    }
}
