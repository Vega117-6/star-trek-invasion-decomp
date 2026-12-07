/** Tim_Upload @ 0x8002D888 (SLUS_009.24) [confirmed]
 * GsGetTimInfo + Vram_Alloc + LoadImage of the pixel data (param_3); Vram_AllocClut + LoadImage of the CLUT with
 * STP bit 0x8000 adjusted (param_4/5/6). Writes the VRAM block to out[0] and CLUT x/y to out+4/+6. Six callers,
 * including Trk_Parse and OVL_GAME.
 */
#include "common.h"

typedef struct { s16 x, y, w, h; } RECT;
typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw;
    u16 ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u16 *clut;
} GsIMAGE;
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 page;
    u16 pixX;
    s16 pixY;
} VramSlot;
typedef struct {
    VramSlot *slot;
    s16 x, y;
} TimHandle;

extern void GsGetTimInfo(void *tim, GsIMAGE *info);
extern VramSlot *Vram_Alloc(s16 w, s16 h, s16 shift);
extern void Vram_AllocClut(RECT *rect);
extern void Gfx_WaitIdle(void);
extern void LoadImage(RECT *rect, void *data);
extern void DrawSync(s32 mode);

void Tim_Upload(u8 *tim, TimHandle *out, s32 doPixels, s32 doClut, s32 noHighBit, s32 firstEntryClear) {
    GsIMAGE info;
    RECT rect;
    VramSlot *slot;
    s32 col;
    s32 row;
    s32 i;
    s32 k;

    GsGetTimInfo(tim + 4, &info);
    if (doPixels) {
        slot = Vram_Alloc(info.pw * 4, info.ph, 0);
        col = slot->page;
        row = 0;
        if (col >= 16) {
            col -= 16;
            row = 0x100;
        }
        row += slot->pixY;
        rect.x = (col << 6) + (((s16)slot->pixX) >> 2);
        rect.y = row;
        rect.w = info.pw;
        rect.h = info.ph;
        Gfx_WaitIdle();
        LoadImage(&rect, info.pixel);
        DrawSync(0);
        if (rect.w + rect.x >= 0x100) {
            rect.w = 0xFF - rect.x;
        }
        if (rect.h + rect.y >= 0x100) {
            rect.h = 0xFF - rect.y;
        }
        out->slot = slot;
    }
    if (doClut) {
        Vram_AllocClut(&rect);
        if (firstEntryClear) {
            info.clut[0] &= 0x7FFF;
            for (i = 1; i < info.cw; i++) {
                k = -0x8000;
                info.clut[i] |= k;
            }
        } else if (!noHighBit) {
            for (i = 0; i < info.cw; i++) {
                k = -0x8000;
                info.clut[i] |= k;
            }
        }
        Gfx_WaitIdle();
        LoadImage(&rect, info.clut);
        DrawSync(0);
        out->x = rect.x;
        out->y = rect.y;
    }
}
