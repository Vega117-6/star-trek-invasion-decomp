#include "common.h"
/** Hud_LoadSprites @ 0x800F2F58 (GAME.OVL) [confirmed]
 * Res_Load of the layout resource (GRAPHICS\HUDFED.TEX, HUDTYPH.TEX, HUDKLI.TEX, HUD2P.TEX: indices 374-377 at
 * 0x80119260+0x18), Tim_Upload of each TIM and table of 16-byte sprite records at 0x8011E61C (Mem_AllocTop).
 */

typedef struct TimHeader {
    u8 pad0[6];
    s16 mode;
    s16 clutX;
    u8 clutY;
    u8 padB;
    s16 width;
    u16 height;
} TimHeader;

typedef struct TimInfo {
    TimHeader *header;
    u16 u;
    u16 v;
} TimInfo;

typedef struct HudSprite {
    s16 tpage;
    s16 clut;
    s16 width;
    u16 height;
    u16 u;
    u16 v;
    s16 offsetX;
    s16 offsetY;
} HudSprite;

void *Res_Load(s32, s32, s32);
void *Mem_AllocTop(s32);
void Mem_Free(void *);
void Tim_Upload(void *, TimInfo *, s32, s32, s32, s32);

extern TimInfo D_80056B28[];
extern HudSprite *D_8011E61C;

void Hud_LoadSprites(s32 count, s32 resId) {
    u8 *res;
    u8 *data;
    HudSprite *sprite;
    u16 i;
    s32 mode;

    res = Res_Load(resId, 0, 0);
    data = res;
    sprite = Mem_AllocTop(count * 16);
    D_8011E61C = sprite;
    for (i = 0; i < count; i++) {
        Tim_Upload(data, D_80056B28, 1, 1, 0, 1);
        sprite->u = D_80056B28[0].u;
        sprite->v = D_80056B28[0].v;
        sprite->width = D_80056B28[0].header->width >> 2;
        sprite->height = D_80056B28[0].header->height;
        sprite->offsetX = 0;
        sprite->offsetY = 0;
        mode = D_80056B28[0].header->mode;
        sprite->tpage = (D_80056B28[0].header->clutX >> 2) + ((mode & 0xF) << 6);
        sprite->clut = D_80056B28[0].header->clutY + ((mode & 0x10) << 4);
        data += *(s32 *)(data + 0x34) + 0x34;
        sprite++;
    }
    Mem_Free(res);
}
