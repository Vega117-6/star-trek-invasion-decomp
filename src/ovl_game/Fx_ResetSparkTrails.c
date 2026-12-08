#include "common.h"
/** Fx_ResetSparkTrails @ 0x800AEAAC (GAME.OVL) [confirmed]
 * Renamed: does not empty the pool; if DAT_800569BC!=0 clears bytes +0x12/+0x13 (previous-screen-position valid
 * flag per viewport, read by Fx_DrawSparkLines, which draws the line from the saved position at +0x14/+0x18 only
 * if the flag is set) of live particles (+0x1F), so that trails do not cross camera cuts (hypothesis on the
 * purpose). Called by Cutscene_Start/End, Game_Main, Versus_PlacePlayerShip; the reason for the DAT_800569BC!=0
 * test is unclear.
 */

typedef struct Spark {
    u8 pad0[0x12];
    u8 a;
    u8 b;
    u8 pad14[0xB];
    u8 active;
    u8 pad20[4];
} Spark;

extern s16 D_8005905C[];
extern Spark *D_8011D61C;
extern s32 D_800569BC;

void Fx_ResetSparkTrails(void) {
    s32 i;
    Spark *s;

    if (D_800569BC != 0) {
        s = D_8011D61C;
        for (i = 0; i < D_8005905C[0]; i++) {
            if (s->active != 0) {
                s->b = 0;
                s->a = 0;
            }
            s++;
        }
    }
}
