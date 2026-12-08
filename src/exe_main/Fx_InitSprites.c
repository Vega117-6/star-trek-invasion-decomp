#include "common.h"
/** Fx_InitSprites @ 0x80025D1C (SLUS_009.24) [confirmed]
 * loads three sprites with Gfx_GetSpriteInfo (16-byte descriptor at *0x80056B68 + index*0x10; writes tpage,
 * clut, 4 UV words): index 0xE3 into 0x8005BBD0 (halo/glow used by Fx_DrawGlowSprite, Fx_DrawWorldSprite,
 * Fx_DrawGlows), 0xE2 into 0x8005B6B8 (no reader found in the decompile), and 0x11E into 0x8005B6D0 (used by
 * Obj_DrawLightPoints, not 0xE3); called from Game_Main.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Gfx_GetSpriteInfo(M2C_UNK *, M2C_UNK);      /* extern */
extern M2C_UNK D_8005B6B8;
extern M2C_UNK D_8005B6D0;
extern M2C_UNK D_8005BBD0;

void Fx_InitSprites(void) {
    Gfx_GetSpriteInfo(&D_8005BBD0, 0xE3);
    Gfx_GetSpriteInfo(&D_8005B6B8, 0xE2);
    Gfx_GetSpriteInfo(&D_8005B6D0, 0x11E);
}
