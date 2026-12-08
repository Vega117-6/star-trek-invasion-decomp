#include "common.h"
/** Msg_Update @ 0x80033C3C (SLUS_009.24) [confirmed]
 * Extracts the next message (index 0x80066636), font 2, splits into lines of 0x50 bytes at 0x800667F4 with
 * Msg_WrapLine (width 300/0x122), draws with Text_DrawCentered from y=0x1F (0x19/0x42 when split), step 0xC,
 * colour 0xA000 faded. Called from Game_Main.
 */

typedef struct {
    s16 count;
    s16 pad0[2];
    s16 index;
    u16 frames[5];
    u16 color[5];
    u16 pad1[5];
    char text[5][0x50];
} MsgTable;

typedef struct {
    s16 active;
    s16 lineCount;
    s16 colorId;
    s16 fadeIn;
    s16 pad;
    char lines[8][0x50];
} MsgState;

extern s16 D_80058DCE, D_80058DCA, D_80058DCC;
extern s16 D_80059046, D_8005BD64;
extern s32 D_80056C90;
extern struct { s16 v; } D_800667E8;
extern MsgState D_800667EA;
extern MsgTable D_80066630;
extern char D_80059AD8[];

extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern s32 Text_GetWidth(char *);
extern void Text_DrawCentered(char *, s32);
extern s32 Gfx_ScaleColor(s32, s32);
extern char *strcpy(char *, char *);
extern s32 Msg_WrapLine(char *, s32);

void Msg_Update(void)
{
    s32 maxWidth;
    s32 width;
    volatile s32 color;
    s32 y;
    s32 i, n;
    s32 idx;
    char *src;

    if (D_80058DCE != 0) {
        return;
    }
    if (D_80059046 != 0) {
        maxWidth = 300;
    } else if (D_80056C90 != 0) {
        maxWidth = 290;
    } else {
        maxWidth = 300;
    }
    if (D_800667EA.active == 0) {
        if (D_80066630.count == 0) {
            return;
        }
        D_80066630.count--;
        Text_SetFont(2);
        idx = D_80066630.index;
        D_800667EA.active = 1;
        D_800667EA.lineCount = 0;
        D_800667EA.fadeIn = 0;
        D_800667E8.v = D_80066630.color[idx];
        D_800667EA.colorId = D_80066630.frames[idx];
        width = Text_GetWidth(D_80066630.text[idx]);
        if (width > maxWidth) {
            src = D_80059AD8;
            strcpy(src, D_80066630.text[D_80066630.index]);
            while (width > 0) {
                n = Msg_WrapLine(src, maxWidth);
                for (i = 0; i < n; i++) {
                    D_800667EA.lines[D_800667EA.lineCount][i] = *src++;
                }
                D_800667EA.lines[D_800667EA.lineCount][n] = 0;
                width -= Text_GetWidth(D_800667EA.lines[D_800667EA.lineCount]);
                D_800667EA.lineCount++;
            }
        } else {
            strcpy(D_800667EA.lines[0], D_80066630.text[D_80066630.index]);
            D_800667EA.lineCount = 1;
        }
        return;
    }
    color = 0xA000;
    if (D_800667EA.fadeIn < 0x20) {
        color = Gfx_ScaleColor(0xA000, D_800667EA.fadeIn << 7);
    } else if (D_800667E8.v < 0x1F) {
        color = Gfx_ScaleColor(0xA000, D_800667E8.v << 7);
    }
    Text_SetFont(2);
    Text_SetColor(color);
    y = 0x1F;
    if (D_80058DCA >= 2) {
        if (D_8005BD64 == 1) {
            y = 0x42;
        } else {
            y = 0x19;
        }
    }
    for (i = 0; i < D_800667EA.lineCount; i++) {
        if (D_80058DCC == D_800667EA.colorId) {
            Text_DrawCentered(D_800667EA.lines[i], y);
            y += 0xC;
        }
    }
    if (D_80058DCC == 0) {
        D_800667EA.fadeIn++;
        D_800667E8.v--;
    }
    if (D_800667E8.v <= 0) {
        D_800667EA.active = 0;
        D_80066630.index++;
        if (D_80066630.index >= 5) {
            D_80066630.index = 0;
        }
    }
}
