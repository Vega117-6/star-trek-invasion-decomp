/** Trk_ResetEngiList @ 0x80038280 (SLUS_009.24) [confirmed]
 * Zeroes 0x80056A84 (count of loaded ENGI chunks, max 0x1E, array 0x80066A40) and 0x80056A88; it is not a queue.
 * Called from Trk_Parse before the chunks.
 */
#include "common.h"

/* identical to Backdrop_ResetRingTables (matched), with its names changed by decomp.wtf */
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

void *D_80056A88;
void *D_80056A84;
static char D_800569F8[] = "%d";
extern Glyph *D_80056B68;
extern char D_8005BBE8[];
extern u16 D_8005C36A;
extern TextState D_80065FB0;

void Trk_ResetEngiList(void) {
    D_80056A84 = NULL;
    D_80056A88 = NULL;
}

void Text_DrawInteger(s32 value, s32 x, s32 y) {
    sprintf(D_8005BBE8, D_800569F8, value);
    Text_Draw(D_8005BBE8, x, y);
}

s32 Text_GetWidth(u8 *s) {
    s32 width;
    s32 c;

    width = 0;
    while (*s != 0) {
        c = *s++ - 0x21;
        if (c == -1) {
            width = width + 1 + D_80065FB0.spaceWidth;
        } else {
            width += D_80056B68[D_80065FB0.font + c].width + D_80065FB0.spacing;
        }
    }
    return width;
}

s16 Text_DrawCentered(char *s, s32 y) {
    return Text_Draw(s, D_8005C36A - ((s16)Text_GetWidth((u8 *)s) >> 1), y);
}

PolyG4 *Backdrop_CreateHaloPrims(u32 color) {
    PolyG4 *prims;
    PolyG4 *p;
    s32 i;
    s32 j;

    prims = Mem_Alloc(0x900);
    p = prims;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            p->c0 = 0;
            p->c1 = 0;
            p->c2 = color;
            p->c3 = color;
            ((u8 *)p)[3] = 8;
            ((u8 *)p)[7] = 0x3A;
            p++;
        }
    }
    return prims;
}

void Text_SetFont(s32 font) {
    D_80065FB0.font = font;
    D_80065FB0.spaceWidth = (font == 2) ? 6 : 5;
}
