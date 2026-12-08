#include "common.h"
/** Versus_DrawScore @ 0x800CB2D8 (GAME.OVL) [confirmed]
 * Format '%d/%d' with the score of the current player and of the opponent (or DAT_8005bd48), right-aligned to
 * g8011db12.
 */

typedef struct VersusPlayer {
    s16 score;
    u8 pad[0x1BE];
} VersusPlayer;

void Text_Draw(char *, s16, s16);
s32 Text_GetWidth(char *);
s32 sprintf(char *, const char *, ...);
extern s16 D_80058DCC;
extern char D_8005BBE8[];
extern s32 D_8005BD48;
extern VersusPlayer D_8005BE50[];
extern char D_8006CC70[];
extern u16 D_8011DB12;
extern s16 D_8011DB14;

void Versus_DrawScore(void) {
    s32 other;
    u16 x;

    other = D_8005BD48;
    if (other == 0) {
        other = (u16)D_8005BE50[(D_80058DCC + 1) & 1].score;
    }
    sprintf(D_8005BBE8, D_8006CC70, D_8005BE50[D_80058DCC].score, (s16)other);
    x = D_8011DB12;
    Text_Draw(D_8005BBE8, (s16)(x - Text_GetWidth(D_8005BBE8)), D_8011DB14);
}
