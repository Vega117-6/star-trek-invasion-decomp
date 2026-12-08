#include "common.h"
/** Ship_SetColorLevelsAndDepthBias @ 0x8010955C (GAME.OVL) [confirmed]
 * Sets +0x100|=0x4000000, 6 color levels ext+8 and 6 targets ext+0x18 = 3000 and ext+0 = argument (depth bias);
 * called by StartCoreBattle with 0xFFFFD8F0 on 5CC and 5C8 and with 5000 on the core.
 */

typedef struct { s32 depthBias; s32 unk4; s16 levelsA[8]; s16 levelsB[6]; } ShipColor;
typedef struct { ShipColor *color; u8 pad[0xFC]; s32 flags; } Ship;
void Ship_SetColorLevelsAndDepthBias(Ship *s, s32 bias) { s32 i; s32 level; s32 f = s->flags; i = 0; level = 3000; f |= 0x4000000; s->flags = f; for (; i < 6; i++) { s->color->levelsA[i] = level; s->color->levelsB[i] = level; s->color->depthBias = bias; } }
