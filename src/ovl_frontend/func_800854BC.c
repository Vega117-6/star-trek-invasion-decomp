#include "common.h"
/** Text_DrawScrolling @ 0x800854BC (FRONTEND.OVL) [confirmed]
 * Draws the text 0x800AB2F4 character by character (0x8003237C) with line breaks, progressive reveal
 * (0x800AAB04), up/down scrolling and arrows 0x7F/0x80 formatted with %c; used by briefing, debriefing and
 * databank
 */

extern s32 D_800AAB00;
extern s32 D_800AAB04;
extern u16 D_800AAB06;
extern s32 D_800AAB08;
extern s32 D_800AAB0C;
extern s32 D_800AAB10;
extern s32 D_800AB2E8;
extern s16 D_800AB2EC;
extern s16 D_800AB2EE;
extern s32 D_800AB2F0;
extern u8 *D_800AB2F4;
extern s32 D_800AB300;
extern char D_800948F8[];
extern s32 D_80093DA4;
extern s32 D_80056BC0;
extern char D_800740D4[];

void Text_SetColor(s32 color);
s16 Text_Draw(char *str, s32 x, s32 y);
int sprintf(char *buf, const char *fmt, ...);

void Text_DrawScrolling(s32 color) {
    char buf[16];
    s32 done = 0;
    s32 r, g, b;
    s8 c;

    if (D_800AAB04 == 0x10000) {
        D_800AB300 = 0;
        D_800AB2E8 = 0;
    }
    D_800AAB00 = 0;
    D_800AAB10 = 0;
    D_800AB2EC = D_800AAB08;
    D_800AB2EE = D_800AAB0C - D_800AB300;
    Text_SetColor(color);

    do {
        c = D_800948F8[0] = D_800AB2F4[D_800AAB00++];
        if (c == 0) {
            D_800AAB04 = 0x8000000;
            done = 1;
            goto finished;
        }
        if (c == '\n') {
            D_800AB2EC = D_800AAB08;
            D_800AB2EE += 14;
        } else {
            D_800AAB10++;
            if (D_800AAB0C - 28 < D_800AB2EE && D_800AB2EE < 240) {
                if (D_800AAB06 - D_800AAB10 < 4) {
                    r = (color & 0xFF) * 4 / 3;
                    g = (color >> 8) & 0xFF;
                    b = (color >> 16) & 0xFF;
                    if (r > 255) r = 255;
                    g = g * 4 / 3;
                    if (g > 255) g = 255;
                    b = b * 4 / 3;
                    if (b > 255) b = 255;
                    color = r | (g << 8) | (b << 16);
                    Text_SetColor(color);
                }
                D_800AB2EC = Text_Draw(D_800948F8, D_800AB2EC, D_800AB2EE);
            }
        }
    } while (D_800AAB10 != (u32)D_800AAB04 >> 16);
    D_800AAB04 += D_80093DA4;
finished:

    if (D_800AB2E8 == 0) {
        if (D_800AAB0C + 140 < D_800AB2EE) {
            D_800AB300++;
        } else if (done && D_800AB300 > 0) {
            D_800AB2E8 = 1;
            D_800AB2F0 = D_800AB300;
        }
    }
    if (D_800AB2E8 != 0) {
        if (D_80056BC0 & 0x10) {
            Text_SetColor(0xFFFFFF);
            if (D_800AB300 > 0) {
                D_800AB300--;
            }
        } else {
            Text_SetColor(0x808080);
        }
        sprintf(buf, D_800740D4, 0x7F);
        Text_Draw(buf, 480, 45);
        if (D_80056BC0 & 0x40) {
            Text_SetColor(0xFFFFFF);
            if (D_800AB300 < D_800AB2F0) {
                D_800AB300++;
            }
        } else {
            Text_SetColor(0x808080);
        }
        sprintf(buf, D_800740D4, 0x80);
        Text_Draw(buf, 480, 205);
    }
}
