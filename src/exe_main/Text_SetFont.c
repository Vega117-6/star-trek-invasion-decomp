#include "common.h"
/** Text_SetFont @ 0x80032228 (SLUS_009.24) [confirmed]
 * Stores the font in 0x80065FB0; space width 5, or 6 for font 2.
 */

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

typedef struct {
    u32 tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 c3;
    u32 xy3;
} PolyG4;

void *Mem_Alloc(s32 size);
s32 sprintf(char *buf, const char *fmt, ...);
s16 Text_Draw(char *s, s16 x, s32 y);
s32 Text_GetWidth(u8 *s);

void *D_80056B54;
void *D_80056B5C;
static char D_800569F8[] = "%d";
extern Glyph *D_80056B68;
extern char D_8005BBE8[];
extern u16 D_8005C36A;
extern TextState D_80065FB0;

void Backdrop_ResetRingTables(void);

void Text_DrawInteger(s32 value, s32 x, s32 y);

s32 Text_GetWidth(u8 *s);

s16 Text_DrawCentered(char *s, s32 y);

PolyG4 *Backdrop_CreateHaloPrims(u32 color);

void Text_SetFont(s32 font) {
    D_80065FB0.font = font;
    D_80065FB0.spaceWidth = (font == 2) ? 6 : 5;
}
