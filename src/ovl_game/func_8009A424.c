/** Menu_DrawRestartPrompt @ 0x8009A424 (GAME.OVL) [confirmed]
 * Draws 'Restart Mission' or 'Restart Match' (if 0x8011daf6) with the Yes/No options (0x8004f90c/0x8004f910),
 * highlighting the selected one.
 */
#include "common.h"

typedef struct MenuState {
    u8 pad[8];
    u32 flags;
} MenuState;

extern s32 Text_Draw(void *str, s32 x, s32 y);
extern void Text_DrawCentered(void *str, s32 y);
extern void Text_SetColor(s32 color);
extern void *D_8004F780;
extern void *D_8004F90C;
extern void *D_8004F910;
extern void *D_8004F924;
extern MenuState *D_80058C9C;
extern s16 D_80058DCA;
extern s16 D_8005BD64;
extern u8 D_8006C860[];
extern s16 D_8011DAF6;

s32 Menu_DrawRestartPrompt(s32 sel, s32 y) {
    s32 wide = 0;
    s32 x;
    s32 colorA;
    s32 colorB;

    if (D_8005BD64 == 1) {
        wide = D_80058DCA >= 2;
    }
    if (D_80058C9C->flags & 0xA0) {
        sel ^= 1;
    }
    x = 0xC;
    if (wide) {
        y -= 0xF;
    } else {
        x = 0x8C;
    }
    Text_SetColor(0xFF7030);
    if (D_8011DAF6) {
        if (wide) {
            Text_DrawCentered(D_8004F924, y);
        } else {
            Text_Draw(D_8004F924, x, y);
        }
    } else {
        if (wide) {
            Text_DrawCentered(D_8004F780, y);
        } else {
            Text_Draw(D_8004F780, x, y);
        }
    }
    if (sel == 0) {
        colorA = 0x303030;
        colorB = 0xA0A0A0;
    } else {
        colorA = 0xA0A0A0;
        colorB = 0x303030;
    }
    if (D_8005BD64 == 1) {
        x += 0xAA;
        if (D_80058DCA >= 2) {
            y += 0xF;
            x = 0x64;
        }
    } else {
        x += 0xAA;
    }
    Text_SetColor(colorA);
    x = Text_Draw(D_8004F90C, x, y);
    Text_SetColor(0xA0A0A0);
    x = Text_Draw(D_8006C860, x, y);
    Text_SetColor(colorB);
    Text_Draw(D_8004F910, x, y);
    return sel;
}
