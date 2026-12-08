#include "common.h"
/** Text_GetWidth @ 0x800322F8 (SLUS_009.24) [confirmed]
 * Sums the glyph widths (table 0x80056B68 + (font+c-0x21)*16 + 0xC) plus spacing; the space width is 0x80065FBA.
 */

typedef struct {
    s16 pad0[6];
    s16 x;
    s16 y;
} Glyph;

typedef struct {
    s32 firstGlyph;
    s16 pad4[3];
    s16 spaceWidth;
    s16 padC;
    s16 spacing;
} Font;

extern Glyph *D_80056B68;
extern s16 D_80065FBA[];
s32 Text_GetWidth(u8 *text) {
    s32 width = 0;
    s32 c;
    u8 ch;
    Font *font;
    s16 *sw;
    s32 m1;

    ch = *text;
    if (ch != 0) {
        m1 = -1;
        sw = D_80065FBA;
        font = (Font *)((u8 *)sw - 0xA);
        do {
            text++;
            c = ch - 0x21;
            if (c == m1) {
                width += 1 + *sw;
            } else {
                width += *(s16 *)((u8 *)D_80056B68 + ((font->firstGlyph + c) << 4) + 0xC) + font->spacing;
            }
            ch = *text;
        } while (ch != 0);
    }
    return width;
}
