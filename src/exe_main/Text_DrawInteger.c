/** Text_DrawInteger @ 0x80032468 (SLUS_009.24) [confirmed]
 * sprintf(0x8005BBE8, '%d', param_1) then Text_Draw(buffer,x,y): prints an integer. Only 2 callers
 * (Mission_UpdateCountdown, Versus_UpdateRoundTimer); the old name Formatted was generic.
 */
#include "common.h"

typedef struct {
    s32 font;           /* 0x0 */
    u8 pad4[0x6];
    s16 spaceWidth;     /* 0xA */
    s16 padC;
    s16 spacing;        /* 0xE */
} TextState;

typedef struct {
    u8 pad0[0xC];
    s16 width;          /* 0xC */
    s16 padE;
} Glyph;

s32 sprintf(char *buf, const char *fmt, ...);
s16 Text_Draw();
s32 Text_GetWidth(u8 *s);

static char D_800569F8[] = "%d";
extern Glyph *D_80056B68;
extern char D_8005BBE8[];
extern u16 D_8005C36A;
extern TextState D_80065FB0;

void Text_DrawInteger(s32 value, s32 x, s32 y) {
    sprintf(D_8005BBE8, D_800569F8, value);
    Text_Draw(D_8005BBE8, x, y);
}

s32 Text_GetWidth(u8 *s) {
    TextState *ts;
    s32 width;
    s32 c;

    width = 0;
    ts = &D_80065FB0;
    while (*s != 0) {
        c = *s++ - 0x21;
        if (c == -1) {
            width = width + 1 + D_80065FB0.spaceWidth;
        } else {
            width += D_80056B68[ts->font + c].width + ts->spacing;
        }
    }
    return width;
}

s16 Text_DrawCentered(char *s, s32 y) {
    s16 w;

    w = Text_GetWidth((u8 *)s);
    return Text_Draw(s, (s16)(D_8005C36A - (w >> 1)), y);
}
