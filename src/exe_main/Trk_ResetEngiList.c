#include "common.h"
/** Trk_ResetEngiList @ 0x80038280 (SLUS_009.24) [confirmed]
 * Zeroes 0x80056A84 (count of loaded ENGI chunks, max 0x1E, array 0x80066A40) and 0x80056A88; it is not a queue.
 * Called from Trk_Parse before the chunks.
 */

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

void Text_DrawInteger(s32 value, s32 x, s32 y);

s32 Text_GetWidth(u8 *s);

s16 Text_DrawCentered(char *s, s32 y);

PolyG4 *Backdrop_CreateHaloPrims(u32 color);

void Text_SetFont(s32 font);
