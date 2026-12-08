#include "common.h"
/** Color_ScaleByIntensity @ 0x800B2778 (GAME.OVL) [confirmed]
 * Maximum of the RGB channels of param_1 and each channel of param_2 multiplied by it >>8, returned as 24-bit
 * RGB; callers Projectile_SpawnTinted, Weapon_InitRaceTemplates, Weapon_FireCompressionPhaser.
 */

u32 Color_ScaleByIntensity(u32 color, u32 scale) {
    u32 out;
    u8 *in = (u8 *)&color;
    u8 *sc = (u8 *)&scale;
    u8 *dst = (u8 *)&out;
    s32 max;

    out = color;
    max = in[0];
    if (max < in[1]) {
        max = in[1];
    }
    if (max < in[2]) {
        max = in[2];
    }
    dst[0] = (sc[0] * max) >> 8;
    dst[1] = (sc[1] * max) >> 8;
    dst[2] = (sc[2] * max) >> 8;
    return out;
}
