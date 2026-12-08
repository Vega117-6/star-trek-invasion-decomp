#include "common.h"
/** PadConfig_LoadPadImages @ 0x80083BCC (FRONTEND.OVL) [confirmed]
 * LoadImage of 4 images 35x92 with CLUT (step 0x1968, group from 0x65A0 per layout) into the VRAM positions of
 * sprites 0x41-0x44 of the sprite table
 */

typedef struct { s16 x, y, w, h; } RECT_;
typedef struct { u8 pad[0x14]; u8 clut[0x2C]; u8 pix[0x1968 - 0x40]; } PadImg;
typedef struct { u16 clut; u16 tpage; u8 pad[4]; u8 u, v; } PadDesc;
typedef struct { u8 pad[8]; u8 *data; } Screen;
typedef struct { u8 pad[4]; PadImg *imgs; } Menu;
void Gfx_WaitIdle(void);
void LoadImage(RECT_ *, void *);

void PadConfig_LoadPadImages(Screen *screen, Menu *menu, s32 mode) {
    RECT_ r1;
    RECT_ r2;
    PadImg *img;
    PadImg *imgs;
    PadDesc *d;
    u8 *base;
    s32 i;

    if (mode >= 3) {
        mode--;
        i = 0;
    }
    imgs = menu->imgs;
    base = screen->data;
    i = 0;
    r1.w = 0x23;
    r1.h = 0x5C;
    r2.w = 0x10;
    r2.h = 1;
    img = imgs + (mode << 2);
    d = (PadDesc *)(base + 0x28A);
    Gfx_WaitIdle();
    d = (PadDesc *)(base + 0x28A);
    do {
        r1.x = (d->u >> 2) + ((d->clut & 0xF) << 6);
        r1.y = d->v + ((d->clut & 0x10) << 4);
        LoadImage(&r1, img->pix);
        i++;
        r2.x = (d->tpage & 0x3F) << 4;
        r2.y = (d->tpage >> 6) & 0x1FF;
        LoadImage(&r2, img->clut);
        img++;
        d++;
    } while (i != 4);
    Gfx_WaitIdle();
}
