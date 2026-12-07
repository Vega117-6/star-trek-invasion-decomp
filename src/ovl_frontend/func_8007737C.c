/** Frontend_LoadSprites @ 0x8007737C (FRONTEND.OVL) [confirmed]
 * Res_Load(0x131) of a TIM archive: for 0x11A sprites does LoadImage of CLUT and pixels, GetTPage/GetClut and
 * writes the 10-byte sprite table (tpage, clut, w, h, u, v) into ctx+8; then hand-adjusts some entries
 */
#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 pad0[6];
    s16 page;
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} VramNode;

typedef struct {
    u16 tpage;
    u16 clut;
    s16 w;
    s16 h;
    u8 u;
    u8 v;
} Sprite;

typedef struct {
    u8 pad0[0x14];
    u16 clut[16];
    s32 size;
    u8 pad38[4];
    s16 w;
    s16 h;
    u8 pixels[4];
} SpriteRes;

typedef struct {
    u8 pad0[8];
    Sprite *sprites;
    u8 padC[0x1C];
    s32 vramMask;
} Frontend;

extern s32 D_80056C20;

void Vram_AddPages(s32 mask);
void *Res_Load(s32 id, s32 a, s32 b);
VramNode *Vram_Alloc(s16 w, s16 h, s16 shift);
void Pool_Free(void *p);
void *Mem_AllocTop(s32 size);
void Mem_Free(void *p);
void LoadImage(Rect *r, void *p);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
void Vram_Reset(void);
void DrawSync(s32 mode);

/* Loads the frontend sprites into VRAM and hand-adjusts a few rectangles */
void Frontend_LoadSprites(Frontend *fe, s32 resId)
{
    Rect clutRect;
    Rect imgRect;
    SpriteRes *data;
    SpriteRes *res;
    VramNode *node;
    Sprite *spr;
    Sprite *end;
    s32 mask;
    s32 clutX;
    s32 column;
    s32 next;
    s32 y;
    s32 page;
    s32 pg;
    s16 firstPage;
    s16 spritePage;

    Vram_AddPages(0xFF00FE00);
    mask = 0xFF00FE00;
    data = Res_Load(resId, 0, 0);
    node = Vram_Alloc(0x40, 0x47, 2);
    firstPage = node->page;
    page = firstPage;
    y = node->y;
    clutRect.w = 0x10;
    clutRect.h = 1;
    mask &= ~(1 << page);
    clutX = (firstPage & 0xF) << 6;
    clutRect.x = clutX;
    clutRect.y = y + ((page & 0x10) << 4);
    Pool_Free(node);
    res = data;
    column = 0;
    D_80056C20 = 0;
    spr = Mem_AllocTop(0xB04);
    end = (Sprite *)((u8 *)spr + 0xB04);
    fe->sprites = spr;
    for (; spr != end; spr++) {
        LoadImage(&clutRect, res->clut);
        imgRect.w = res->w;
        imgRect.h = res->h;
        node = Vram_Alloc(imgRect.w, imgRect.h, 2);
        spritePage = node->page;
        pg = spritePage;
        imgRect.x = node->x + ((spritePage & 0xF) << 6);
        mask &= ~(1 << pg);
        imgRect.y = node->y + ((node->page & 0x10) << 4);
        LoadImage(&imgRect, res->pixels);
        spr->tpage = GetTPage(0, 1, (node->page & 0xF) << 6, (node->page & 0x10) << 4);
        spr->clut = GetClut(clutRect.x, clutRect.y);
        spr->w = node->width << 2;
        spr->h = node->height;
        spr->u = node->x << 2;
        spr->v = node->y;
        Pool_Free(node);
        D_80056C20 = 0;
        next = (column + 0x10) & 0x30;
        column = next;
        if (next == 0) {
            clutRect.y++;
        }
        clutRect.x = clutX + next;
        res = (SpriteRes *)((u8 *)res + (res->size + 0x34));
    }
    Vram_Reset();
    Vram_AddPages(mask);
    fe->vramMask = mask;
    DrawSync(0);
    Mem_Free(data);

    {

    fe->sprites[107].h = 0xE;
    fe->sprites[236] = fe->sprites[279];
    fe->sprites[239] = fe->sprites[279];
    fe->sprites[236].h = 8;
    fe->sprites[239].h = 8;
    fe->sprites[236].w = 0x50;
    fe->sprites[239].w = 0x50;
    fe->sprites[236].v += 0xC;
    fe->sprites[150].w -= 2;
    fe->sprites[39].h -= 0xF;
    fe->sprites[41].h -= 3;
    fe->sprites[278].clut = fe->sprites[35].clut;
    fe->sprites[278].tpage = fe->sprites[35].tpage;
    fe->sprites[278].u = fe->sprites[35].u;
    fe->sprites[278].v = fe->sprites[35].v;
    fe->sprites[278].w = 0x78;
    fe->sprites[278].h = 0x13;
    fe->sprites[279] = fe->sprites[278];
    fe->sprites[279].v += 0x13;
    fe->sprites[35].v += 0x26;
    fe->sprites[35].w = 0x4C;
    fe->sprites[35].h = 0xD;
    fe->sprites[211] = fe->sprites[35];
    fe->sprites[211].v += 0xD;
    fe->sprites[102].v += 0xF;
    fe->sprites[102].h -= 0xF;
    }
}
