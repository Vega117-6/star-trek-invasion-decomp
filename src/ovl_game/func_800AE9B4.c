/** Fx_DrawSparkPool @ 0x800AE9B4 (GAME.OVL) [confirmed]
 * Verified: if 0x8011D618 clears the translation of matrix 0x8005B400 (+0x14..+0x1C),
 * SetRotMatrix/SetTransMatrix, clears the flag and calls Fx_DrawSparkLines(pool 0x8011D61C, viewport
 * DAT_80058DCC, camera DAT_80058C98+8, DAT_8005905C); the primitives are semi-transparent LINE_G2 (0x52) with
 * GTE projection (rtps), in the drawing of 80035004 (another batch). Called by Game_Main per viewport.
 */
#include "common.h"

typedef struct Mat { s16 m[10]; s32 t[3]; } Mat;
extern Mat D_8005B400;
s32 SetRotMatrix(Mat *);
s32 SetTransMatrix(Mat *);
void Fx_DrawSparkLines(s32, s16, s32, s16);
extern s16 D_80058DCC;
extern s16 D_8005905C;
extern s32 D_8011D618;
extern s32 D_8011D61C;
extern s32 D_80058C98;void Fx_DrawSparkPool(void) {
    if (D_8011D618 != 0) {
        D_8005B400.t[0] = 0;
        D_8005B400.t[1] = 0;
        D_8005B400.t[2] = 0;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        D_8011D618 = 0;
        Fx_DrawSparkLines(D_8011D61C, D_80058DCC, D_80058C98 + 8, D_8005905C);
    }
}
