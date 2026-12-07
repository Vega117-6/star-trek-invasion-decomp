/** CheatMenu_Draw @ 0x800C1D94 (GAME.OVL) [confirmed]
 * Draws and navigates the entries of table 0x80116dcc: 'One Hit Kill', 'Player Can't Die', 'All Weapons', 'Back'
 * (strings 0x8004f790..0x8004f7bc).
 */
#include "common.h"

typedef struct {
    s32 id;
    void (*draw)(s32 y, s32 selected);
} CheatEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pressed;
} PadState;

extern char *D_8004F6E8[];
extern s32 D_80116DC8;
extern CheatEntry D_80116DCC[];
extern s16 D_80058DCA;
extern PadState *D_8011D8C0;

void Text_SetColor(s32 color);
void Text_Draw(char *text, s32 x, s32 y);

void CheatMenu_Draw(void)
{
    s16 i;
    s16 y;
    s32 old;
    void (*draw)(s32, s32);

    y = 0x32;
    for (i = 0; i < 4; i++) {
        if (i == D_80116DC8) {
            Text_SetColor(0x808080);
        } else {
            Text_SetColor(0x202020);
        }
        if (D_80058DCA != 2 || D_80116DCC[i].id != 0x35) {
            Text_Draw(D_8004F6E8[D_80116DCC[i].id], 0x5A, y);
            draw = D_80116DCC[i].draw;
            if (i == D_80116DC8) {
                draw(y, 1);
            } else {
                draw(y, 0);
            }
            y += 12;
        }
    }
    if (D_8011D8C0->pressed & 0x10) {
        old = D_80116DC8;
        D_80116DC8 = old - 1;
        if (D_80058DCA == 2 && D_80116DC8 > 0 && D_80116DCC[D_80116DC8].id == 0x35) {
            D_80116DC8 = old - 2;
        }
        if (D_80116DC8 < 0) {
            D_80116DC8 = 3;
        }
    }
    if (D_8011D8C0->pressed & 0x40) {
        old = D_80116DC8;
        D_80116DC8 = old + 1;
        if (D_80058DCA == 2 && D_80116DC8 < 4 && D_80116DCC[D_80116DC8].id == 0x35) {
            D_80116DC8 = old + 2;
        }
        if (D_80116DC8 >= 4) {
            D_80116DC8 = 0;
        }
    }
}
