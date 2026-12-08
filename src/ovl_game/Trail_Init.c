#include "common.h"
/** Trail_Init @ 0x800D77F0 (GAME.OVL) [confirmed]
 * Mem_Alloc(0x1b30)=30 trails x 0xe8 bytes in g8011e0f4 (zeroes +0 and flag +0x28), zeroes the circular index
 * g8011e0e4; then 26 Gfx_SetSpriteFromAtlas(DAT_80056b68+off) into the 16-byte descriptors: g8011def0
 * (atlas+0x1130, trail sprite 0), df00 (+0x1140, trail sprite 1 and Fx_DrawAttachedGlow glow), df10, df40
 * (+0xe30, Fx_DrawScreenLineQuad quad), df20, df70..e060 (16 entries), e070, df30, e0b0 (+0x1160,
 * Fx_DrawFlareSprite flare), e0c0, e0d0; then computes reduced UV variants (df50..df6c, e080..e0ac). Called from
 * Fx_InitAll.
 */

typedef struct { u8 b[16]; } Sprite;
typedef struct { s16 active; s16 pad[19]; s16 flag; s8 rest[0xE8 - 0x2A]; } TrailSlot;

extern void *Mem_Alloc(s32 size);
extern void Gfx_SetSpriteFromAtlas(Sprite *sprite, void *atlas, s32 arg);

extern u8 *D_80056B68;
extern Sprite D_8011DEF0[];
extern s32 D_8011E0E4;
extern TrailSlot *D_8011E0F4;

void Trail_Init(void) {
    TrailSlot *base;
    TrailSlot *slot;
    s32 i;

    base = Mem_Alloc(0x1B30);
    D_8011E0F4 = base;
    for (i = 0, slot = base; i < 30; i++) {
        slot->flag = 0;
        slot->active = 0;
        slot++;
    }
    D_8011E0E4 = 0;
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[0], D_80056B68 + 0x1130, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[1], D_80056B68 + 0x1140, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[2], D_80056B68 + 0x1150, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[5], D_80056B68 + 0xE30, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[3], D_80056B68 + 0x1210, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[8], D_80056B68 + 0x1020, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[9], D_80056B68 + 0x1030, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[10], D_80056B68 + 0x1040, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[11], D_80056B68 + 0x1050, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[12], D_80056B68 + 0x1060, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[13], D_80056B68 + 0x1070, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[14], D_80056B68 + 0x1080, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[15], D_80056B68 + 0x1090, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[16], D_80056B68 + 0x10A0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[17], D_80056B68 + 0x10B0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[18], D_80056B68 + 0x10C0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[19], D_80056B68 + 0x10D0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[20], D_80056B68 + 0x10E0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[21], D_80056B68 + 0x10F0, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[22], D_80056B68 + 0x1100, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[23], D_80056B68 + 0x1110, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[24], D_80056B68 + 0x1200, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[4], D_80056B68 + 0x1230, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[28], D_80056B68 + 0x1160, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[29], D_80056B68 + 0x1120, 0);
    Gfx_SetSpriteFromAtlas(&D_8011DEF0[30], D_80056B68 + 0x1170, 0);
    D_8011DEF0[6] = D_8011DEF0[5];
    D_8011DEF0[6].b[1] += (s16)*(u16 *)(D_80056B68 + 0xE36) / 2;
    D_8011DEF0[6].b[5] += (s16)*(u16 *)(D_80056B68 + 0xE36) / 2;
    D_8011DEF0[7] = D_8011DEF0[5];
    D_8011DEF0[7].b[1] += (s16)*(u16 *)(D_80056B68 + 0xE36) / 2 - 2;
    D_8011DEF0[7].b[5] += (s16)*(u16 *)(D_80056B68 + 0xE36) / 2 - 2;
    D_8011DEF0[7].b[9] -= (s16)*(u16 *)(D_80056B68 + 0xE36) / 2 - 2;
    D_8011DEF0[7].b[13] -= (s16)*(u16 *)(D_80056B68 + 0xE36) / 2 - 2;
    D_8011DEF0[25] = D_8011DEF0[4];
    D_8011DEF0[25].b[4] -= *(s16 *)(D_80056B68 + 0x1234) * 2 / 3;
    D_8011DEF0[25].b[12] -= *(s16 *)(D_80056B68 + 0x1234) * 2 / 3;
    D_8011DEF0[26] = D_8011DEF0[4];
    D_8011DEF0[26].b[0] += (s16)*(u16 *)(D_80056B68 + 0x1234) / 3;
    D_8011DEF0[26].b[8] += (s16)*(u16 *)(D_80056B68 + 0x1234) / 3;
    D_8011DEF0[26].b[4] -= (s16)*(u16 *)(D_80056B68 + 0x1234) / 3;
    D_8011DEF0[26].b[12] -= (s16)*(u16 *)(D_80056B68 + 0x1234) / 3;
    D_8011DEF0[27] = D_8011DEF0[4];
    D_8011DEF0[27].b[0] += *(s16 *)(D_80056B68 + 0x1234) * 2 / 3;
    D_8011DEF0[27].b[8] += *(s16 *)(D_80056B68 + 0x1234) * 2 / 3;
}
