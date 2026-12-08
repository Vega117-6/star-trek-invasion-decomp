#include "common.h"
/** Versus_UpdateRoundTimer @ 0x800C9054 (GAME.OVL) [confirmed]
 * Read: draws the countdown 0x8011DAE6/30, entry 0x36A at 300 frames, Versus_DrawScore; at zero calls
 * Versus_EndRound(1) (tie on time); increments the alive-time counters (0x8005BE58/0x8005C018).
 */

typedef struct Ship {
    u8 pad[0x3C];
    s32 score;
} Ship;

void Text_SetFont(s32);
void Text_SetColor(s32);
void Text_DrawInteger(s16, s16, s16);
void Voice_Queue(s32);
void Versus_DrawScore(void);
void Versus_EndRound(s32);

extern s16 D_80058DCC;
extern s16 D_8005BD64;
extern u16 D_8005C36A;
extern s16 D_8011DAE6;
extern s16 D_8011DAE8[];
extern s32 D_800569BC;
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;
extern s32 D_8005BE58[];
extern s32 D_8005C018[];

void Versus_UpdateRoundTimer(void) {
    s16 x;
    s16 y;

    Text_SetFont(2);
    Text_SetColor(0x808080);
    if (D_8011DAE6 != 0) {
        if (D_8011DAE6 == 0x12C && D_80058DCC == 0) {
            Voice_Queue(0x36A);
        }
        if (D_8011DAE6 >= 0xB4 || !(D_800569BC & 8)) {
            x = 0x70;
            if (D_8005BD64 == 0) {
                y = 0xD;
                x = D_8005C36A - 0xA;
            } else {
                y = 0x18;
            }
            Text_DrawInteger(D_8011DAE6 / 30, x, y);
        }
    }
    Versus_DrawScore();
    if (D_80058DCC == 0) {
        if (D_8011DAE8[0] != 0) {
            D_8011DAE8[0]--;
        } else if (D_8011DAE6 != 0) {
            D_8011DAE6--;
            if (D_8011DAE6 <= 0) {
                Versus_EndRound(1);
            }
        }
        if (D_80115ED4->score > 0) {
            D_8005BE58[0]++;
        }
        if (D_80115ED8->score > 0) {
            D_8005C018[0]++;
        }
    }
}
