/** Text_DrawSplitLine @ 0x800988B0 (GAME.OVL) [confirmed]
 * If players (80058dca) > 1 and 8005bd64==1 copies the string up to the first space into 8011c558 and centers it
 * at y-0x1b, then the rest at y-0xf, with Text_DrawCentered 80032294; otherwise a single line; no direct caller.
 */
#include "common.h"

extern s16 D_80058DCA;
extern s16 D_8005BD64;
extern u8 D_8011C558[];

extern void Text_DrawCentered(u8 *, s32, u8 *);
void Text_DrawSplitLine(u8 *text, s32 x, u8 *end) {
    u8 *p = text;
    u8 *out;
    u8 c;

    if (D_80058DCA >= 2 && D_8005BD64 == 1) {
        out = D_8011C558;
        if (*p != 0x20) {
            do {
                c = *p;
                p++;
                *out = c;
                out++;
            } while (*p != 0x20);
        }
        *out = 0;
        Text_DrawCentered(D_8011C558, x - 0x1B, out);
        c = *p;
        out = D_8011C558;
        if (c != 0) {
            do {
                p++;
                *out = c;
                c = *p;
                out++;
            } while (c != 0);
        }
        *out = 0;
        Text_DrawCentered(D_8011C558, x - 0xF, out);
    } else {
        Text_DrawCentered(text, x, end);
    }
}
