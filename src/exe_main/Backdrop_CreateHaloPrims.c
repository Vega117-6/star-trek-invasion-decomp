/** Backdrop_CreateHaloPrims @ 0x80032730 (SLUS_009.24) [confirmed]
 * Verified: Mem_Alloc(0x900) = 2 sets x 32 POLY_G4 of 0x24 bytes, tag len 8, code 0x3A (G4 0x38 + semi-
 * transparent); vertex colours 0 and 1 = 0 (black), vertices 2 and 3 = param_1 (halo colour); coordinates
 * written by Backdrop_DrawHalo (two sets for the parity of 0x800569BC). Callers: Mission_SpawnBackdropObject
 * (GAME 0x8008A524) and ...Class9 (0x8008A7FC), per viewport (second set if 0x80058DCA>=2) into obj+0x74/+0x78.
 * Renamed to mirror Backdrop_CreateRingPrims; used only by background objects.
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

void Backdrop_ResetRingTables(void) {
    D_80056B5C = NULL;
    D_80056B54 = NULL;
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
