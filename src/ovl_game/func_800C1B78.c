#include "common.h"
/** PauseMenu_InitLayout @ 0x800C1B78 (GAME.OVL) [confirmed]
 * Read in part: sets the layout variables 0x8011D8B8..FC (e.g. 0x8011D8E4=0x118, 0x8011D8EC=0x14,
 * 0x8011D8EE=0x2A); sole caller Game_Main.
 */

extern u16 D_8005C368;
extern s32 D_8011D8BC;
extern s16 D_8011D8DE;
extern s16 D_8011D8E0;
extern s16 D_8011D8E8;
extern s16 D_8011D8EC;
extern s16 D_8011D8EE;
extern s16 D_8011D8F2;
extern s16 D_8011D8E4[];

void PauseMenu_InitLayout(void) {
    s32 n, a, b, c; u16 frames;
    u16 h;
    u16 *p;
    a = -0x5D00;
    p = (u16 *)&D_8011D8DE;
    n = 12 + ((u32)p >> 31 >> 1);
    do { a = a / n; } while (0);
    do { b = -48384 / n; } while (0);

    c = -56576;
    h = D_8005C368;
    p = (u16 *)((u32)D_8011D8E4 >> 31 >> 1 | (u32)D_8011D8E4);
    p[0] = 0x118;
    do { c = c / n; } while (0);
    D_8011D8EC = 0x14;
    D_8011D8EE = 0x2A;
    frames = 12 + ((u32)c >> 31 >> 1);
    D_8011D8F2 = 0xE;
    do { } while (0);
    D_8011D8BC = 0x2080;
    D_8011D8E8 = 0;
    D_8011D8DE = frames;
    *(s32 *)&p[-22] = 0x66DD;
    p[-10] = 0x8000;
    p[-9] = 0x2000;
    p[9] = 0x2D;
    p[8] = 0xBE;
    p[10] = 0x1E;
    p[-8] = 0;
    p[-4] = frames;
    p[11] = 0;
    p[12] = 1;
    do { D_8011D8E0 = (s16) (((s32) (h << 0x10) >> 0x11) - 0x8C); } while (0);
    p[-7] = a;
    p[-6] = b;
    p[-5] = c;
}
