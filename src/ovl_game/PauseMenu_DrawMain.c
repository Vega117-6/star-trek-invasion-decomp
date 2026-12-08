#include "common.h"
/** PauseMenu_DrawMain @ 0x800C3084 (GAME.OVL) [confirmed]
 * Called by Game_PauseMenu; 'Paused' / '%s %d  %s' (Player N Paused), 'Insert Controller', menu entries with
 * callbacks from g8011d910.
 */

typedef struct PauseItem {
    s32 label;
    void (*draw)(s32 y, s32 selected);
} PauseItem;

typedef struct Pad {
    u8 pad0[8];
    s32 pressed;
} Pad;

extern char *D_8004F6E8[];
extern char *D_8004F754;
extern char *D_8004F758;
extern char *D_8004F950;
extern char *D_8004F954;
extern char *D_8004F958;
extern s16 D_80056B90;
extern s16 D_80056B92;
extern s16 D_80058DCA;
extern s16 D_80058E10;
extern char D_8005BBE8[];
extern char D_8006CA6C[];
extern char D_8006CA70[];
extern char D_8006CA7C[];
extern char D_8006CA84[];
typedef struct PauseState {
    s32 normalColor;      /* 0x00 */
    u8 pad04[4];
    Pad *pad;             /* 0x08 */
    u8 pad0C[0xC];
    s16 color[3];         /* 0x18 */
    s16 delta[3];         /* 0x1E */
    s16 timer;            /* 0x24 */
    s16 period;           /* 0x26 */
    s16 labelX;           /* 0x28 */
    u8 pad2A[6];
    s16 selected;         /* 0x30 */
    u8 pad32[2];
    s16 labelDx;          /* 0x34 */
    s16 rowY;             /* 0x36 */
    u8 pad38[2];
    s16 rowH;             /* 0x3A */
    u8 pad3C[0xC];
    s16 confirm;          /* 0x48 */
    s16 level;            /* 0x4A */
    u8 pad4C[6];
    s16 briefing;         /* 0x52 */
    u8 pad54[4];
    PauseItem *items;     /* 0x58 */
} PauseState;

typedef struct ColorCycle {
    s16 color[3];
    s16 delta[3];
    s16 timer;
    s16 period;
} ColorCycle;

extern PauseState D_8011D8B8;
extern ColorCycle D_8011D8D0;

void Snd_Play(s32 id, s32 vol);
void Text_SetFont(s32 font);
void Text_SetColor(s32 color);
s16 Text_GetWidth(char *s);
s32 Text_Draw(char *s, s32 x, s32 y);
void Text_DrawCentered(char *s, s32 y);
int sprintf(char *buf, const char *fmt, ...);

void PauseMenu_DrawMain(s32 y, s32 count, s32 itemCount) {
    s32 highlight;
    PauseItem *item;
    s32 i;
    s16 row;
    s32 rowY;
    void (*draw)(s32, s32);

    if (D_8011D8B8.confirm == 0) {
        if (D_8011D8B8.pad->pressed & 0x10) {
            if (--D_8011D8B8.selected < 0) {
                D_8011D8B8.selected = itemCount - 1;
            }
            Snd_Play(0x30, 0xF);
        }
        if (D_8011D8B8.pad->pressed & 0x40) {
            if (++D_8011D8B8.selected >= itemCount) {
                D_8011D8B8.selected = 0;
            }
            Snd_Play(0x30, 0xF);
        }
    }
    D_8011D8D0.color[0] -= D_8011D8D0.delta[0];
    D_8011D8D0.color[1] -= D_8011D8D0.delta[1];
    D_8011D8D0.color[2] -= D_8011D8D0.delta[2];
    if (--D_8011D8D0.timer <= 0) {
        D_8011D8D0.delta[0] = -D_8011D8D0.delta[0];
        D_8011D8D0.delta[1] = -D_8011D8D0.delta[1];
        D_8011D8D0.delta[2] = -D_8011D8D0.delta[2];
        D_8011D8D0.timer = D_8011D8D0.period;
    }
    {
        s32 hr, hg, hb;
        hr = D_8011D8D0.color[0];
        hg = D_8011D8D0.color[1];
        hb = D_8011D8D0.color[2];
        highlight = (hr >> 8) + ((hg >> 8) << 8) + ((hb >> 8) << 16);
    }
    Text_SetFont(2);
    Text_SetColor(0xC08080);
    if (D_8011D8B8.briefing == 0) {
        if (D_80058DCA == 1) {
            sprintf(D_8005BBE8, D_8006CA6C, D_8004F758);
        } else {
            sprintf(D_8005BBE8, D_8006CA70, D_8004F754, D_8011D8B8.level + 1, D_8004F758);
        }
        Text_Draw(D_8005BBE8, 0x100 - (Text_GetWidth(D_8005BBE8) >> 1), y + 0xE);
    }
    if (D_8011D8B8.briefing != 0) {
        sprintf(D_8005BBE8, D_8006CA7C, D_8004F754, D_8011D8B8.level + 1);
        Text_DrawCentered(D_8005BBE8, y + 5);
        Text_DrawCentered(D_8004F950, y + 0x10);
        sprintf(D_8005BBE8, D_8006CA84, D_8004F954, D_8011D8B8.level + 1, D_8004F958);
        Text_DrawCentered(D_8005BBE8, y + 0x1B);
        if ((D_8011D8B8.level == 0 && D_80056B90 != 0) || (D_8011D8B8.level == 1 && D_80056B92 != 0)) {
            D_8011D8B8.briefing = 0;
        }
    } else {
        if ((D_8011D8B8.level == 0 && D_80056B90 == 0) || (D_8011D8B8.level == 1 && D_80056B92 == 0)) {
            D_8011D8B8.briefing = 1;
        }
    }
    item = D_8011D8B8.items;
    row = 0;
    rowY = y + D_8011D8B8.rowY;
    for (i = 0; i < count; i++) {
        if (i == 4 && D_80058E10 == 0) {
            i = 5;
            item++;
        }
        if (row == D_8011D8B8.selected) {
            Text_SetColor(highlight);
        } else {
            Text_SetColor(D_8011D8B8.normalColor);
        }
        Text_Draw(D_8004F6E8[item->label], D_8011D8B8.labelX + D_8011D8B8.labelDx, rowY);
        draw = D_8011D8B8.items[i].draw;
        if (row == D_8011D8B8.selected) {
            draw(rowY, 1);
        } else {
            draw(rowY, 0);
        }
        row++;
        rowY += D_8011D8B8.rowH;
        item++;
    }
}
