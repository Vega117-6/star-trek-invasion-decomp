#include "common.h"
/** MemCardMenu_DrawSaveInfo @ 0x80086D2C (FRONTEND.OVL) [confirmed]
 * Read: up to 6 Text_DrawCentered calls with strings from table 0x80098460 indicated by param_1[0..5] at the
 * lines y 0x4B, 0x5F, 0x73, 0x87, 0x9B...
 */

void Text_DrawCentered(char *text, s32 y);
extern char *D_80098460[];

void MemCardMenu_DrawSaveInfo(s32 *info) {
    if (info[0] != 0) {
        Text_DrawCentered(D_80098460[info[0]], 0x4B);
    }
    if (info[1] != 0) {
        Text_DrawCentered(D_80098460[info[1]], 0x5F);
    }
    if (info[2] != 0) {
        Text_DrawCentered(D_80098460[info[2]], 0x73);
    }
    if (info[3] != 0) {
        Text_DrawCentered(D_80098460[info[3]], 0x87);
    }
    if (info[4] != 0) {
        Text_DrawCentered(D_80098460[info[4]], 0x9B);
    }
    if (info[5] != 0) {
        Text_DrawCentered(D_80098460[info[5]], 0xC1);
    }
}
