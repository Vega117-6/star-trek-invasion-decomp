#include "common.h"
/** Versus_DrawPrepareForBattle @ 0x800C927C (GAME.OVL) [confirmed]
 * Strings 'Prepare for' and 'Battle' with format '%s %s'; when the g8011daf2 timer expires goes to state 1.
 */

extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern void Versus_DrawScore(void);
extern void Text_DrawCentered(s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern s32 sprintf();
extern s32 D_8004F874;
extern s32 D_8004F878;
extern u8 D_8005BBE8[];
extern u8 D_8006CC68[];
extern s16 D_80058DCC;
extern s16 D_8005BD64;
extern s16 D_8011DAF8;
extern u16 D_8011DAF2[];
extern s16 D_8011DAF0;
typedef struct { s16 value; u8 pad[0x1BE]; } VersusSlot;
extern VersusSlot D_8005BE72[];

void Versus_DrawPrepareForBattle(void) {
    u16 temp;
    s16 i;
    s16 next;

    Text_SetFont(2);
    Text_SetColor(0x8080B0);
    Versus_DrawScore();
    if (D_80058DCC == D_8011DAF8) {
        if (D_8005BD64 == 0) {
            u8 *buf = D_8005BBE8;

            sprintf(buf, D_8006CC68, D_8004F874, D_8004F878);
            Text_DrawCentered((s32)buf, 0x31);
        } else {
            Text_DrawCentered(D_8004F874, 0x43);
            Text_DrawCentered(D_8004F878, 0x4E);
        }
    }
    if (D_80058DCC == 0) {
        u16 *timer = D_8011DAF2;

        temp = *timer - 1;
        *timer = temp;
        if ((temp << 0x10) <= 0) {
            D_8011DAF0 = 1;
            Fx_AddScreenFlash(0xF0, 0xF0, 0xF0);
            i = 0;
            do {
                D_8005BE72[i].value = 0;
                next = i + 1;
                i = next;
            } while (next < 2);
        }
    }
}
