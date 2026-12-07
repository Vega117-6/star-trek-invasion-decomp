/** Fx_DrawFlareSprite @ 0x800EB498 (GAME.OVL) [confirmed]
 * Args: (xy short[2], depth, color+code word for quad 1, color for quad 2, [optional object, scale]);
 * Trail_DrawAll passes 0x2e000000|color and 0x2e808080 with object 0 and scale 0x1ae. Random angle from xorshift
 * on 0x8005695C, pixel size = (0x40000/z)*scale>>8 clamped to 10..100 (it is the size that is clamped, not the
 * depth); emits 2 rotated POLY_FT4 (9 words, 0x9000000): the second (core, color param_4) has half the size and
 * the same rotation, Y axis halved for pixel aspect; UV from g8011e0b0..bc (atlas+0x1160); if object!=0 without
 * flag 0x60000 brings the depth closer by 15000. All CPU (point already projected). Callers: Trail_DrawAll,
 * Beam_DrawFlares.
 */
#include "common.h"

typedef struct { u16 x; u16 y; } Pt;
typedef struct { s32 pad[0x3F]; u32 flags; } FlareOwner;

s32 rsin(s32);
s32 rcos(s32);
void Gfx_AddPrimByDepthLen(s32, void *, s32);
extern u8 *D_80056B18;
extern s32 D_8011E0B0[];
extern s32 D_8011E0B4;
extern s32 D_8011E0B8;
extern s32 D_8011E0BC;
extern s32 g_RandomSeed;

void Fx_DrawFlareSprite(Pt *pos, s32 depth, s32 color0, s32 color1, FlareOwner *owner, s32 scale) {
    s32 seed;
    s32 angle;
    s32 size;
    s32 sn;
    s32 cs;
    u8 *p;

    seed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = seed;
    angle = (seed & 0x7FFFFFFF) % 4095;
    size = 0x40000 / depth;
    size = (size * scale) >> 8;
    if (size > 100) size = 100;
    if (size < 10) size = 10;
    sn = rsin(angle) * size;
    cs = rcos(angle) * size;
    if (owner != 0) {
        scale = 0x60000;
        if (!(owner->flags & scale)) {
            depth -= 0x3A98;
            if (depth < 0) {
                depth = 0; p = 0;
            }
        }
    }
    *(s16 *)(D_80056B18 + 0x8) = pos->x + (sn >> 12);
    *(s16 *)(D_80056B18 + 0xA) = pos->y - (cs >> 13);
    *(s16 *)(D_80056B18 + 0x10) = pos->x + (cs >> 12);
    *(s16 *)(D_80056B18 + 0x12) = pos->y + (sn >> 13);
    *(s16 *)(D_80056B18 + 0x18) = pos->x - (cs >> 12);
    *(s16 *)(D_80056B18 + 0x1A) = pos->y - (sn >> 13);
    *(s16 *)(D_80056B18 + 0x20) = pos->x - (sn >> 12);
    *(s16 *)(D_80056B18 + 0x22) = pos->y + (cs >> 13);
    *(s32 *)(D_80056B18 + 0x4) = color0;
    *(s32 *)(D_80056B18 + 0xC) = D_8011E0B0[0];
    *(s32 *)(D_80056B18 + 0x14) = D_8011E0B4;
    *(s32 *)(D_80056B18 + 0x1C) = D_8011E0B8;
    *(s32 *)(D_80056B18 + 0x24) = D_8011E0BC;
    Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x9000000);
    *(s16 *)(D_80056B18 + 0x30) = pos->x + (sn >> 13);
    *(s16 *)(D_80056B18 + 0x32) = pos->y - (cs >> 14);
    *(s16 *)(D_80056B18 + 0x38) = pos->x + (cs >> 13);
    *(s16 *)(D_80056B18 + 0x3A) = pos->y + (sn >> 14);
    *(s16 *)(D_80056B18 + 0x40) = pos->x - (cs >> 13);
    *(s16 *)(D_80056B18 + 0x42) = pos->y - (sn >> 14);
    *(s16 *)(D_80056B18 + 0x48) = pos->x - (sn >> 13);
    *(s16 *)(D_80056B18 + 0x4A) = pos->y + (cs >> 14);
    {
        p = D_80056B18;
        D_80056B18 = p + 0x28;
        *(s32 *)(p + 0x34) = D_8011E0B0[0];
        *(s32 *)(p + 0x3C) = D_8011E0B4;
        *(s32 *)(p + 0x44) = D_8011E0B8;
        *(s32 *)(p + 0x4C) = D_8011E0BC;
        *(s32 *)(p + 0x2C) = color1;
        Gfx_AddPrimByDepthLen(depth, p + 0x28, 0x9000000);
    }
    D_80056B18 += 0x28;
}
