#include "common.h"
/** Backdrop_ResetRingTables @ 0x800324CC (SLUS_009.24) [confirmed]
 * Verified: writes 0 to 0x80056B5C and 0x80056B54 (pointers to the two Fx_InitRingTables tables) so they get
 * reallocated. Called from Game_Main. Renamed: the tables only serve the rings of background objects
 * (Backdrop_CreateRingPrims/Backdrop_DrawRing).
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

void Backdrop_ResetRingTables(void) {
    D_80056B5C = NULL;
    D_80056B54 = NULL;
}

void Text_DrawInteger(s32 value, s32 x, s32 y);

s32 Text_GetWidth(u8 *s);

s16 Text_DrawCentered(char *s, s32 y);

PolyG4 *Backdrop_CreateHaloPrims(u32 color);

void Text_SetFont(s32 font);
