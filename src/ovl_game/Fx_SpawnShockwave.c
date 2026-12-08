#include "common.h"
/** Fx_SpawnShockwave @ 0x8010CF5C (GAME.OVL) [confirmed]
 * Param (obj, color, radius shift). Callers: Fx_SpawnShipExplosion (color 0x404040, shift 0) and Vortex_Activate
 * (0x800FDB14). Picks the slot with minimum life among the 5 of 0x8012097C and writes: +0 pos = obj+0x14 (4
 * words), +0x10 scale = obj+0xD, +0x12 life 0x1E, +0x14 radius 0, +0x18 growth 0x100000, +0x1C shift = param_3,
 * +0x20 color = param_2 with high byte 0x2E (semi-transparent FT4, set at +0x23).
 */

typedef struct { u8 r, g, b, cd; } ShockColor;
typedef struct { s32 v[4]; } Vec4W;
typedef struct {
    Vec4W pos;
    s16 size;
    s16 life;
    s32 radius;
    s32 speed;
    s32 param;
    ShockColor color;
} Shockwave;
typedef struct {
    u8 pad0[0xD];
    s8 size;
    u8 pad1[6];
    Vec4W pos;
} ShockSource;

extern Shockwave *D_8012097C;

void Fx_SpawnShockwave(ShockSource *obj, s32 color, s32 param) {
    s16 i;
    s16 best;
    Shockwave *chosen;
    Shockwave *s;

    best = 0x1F;
    chosen = NULL;
    for (i = 0; i < 5; i++) {
        if (D_8012097C[i].life < best) {
            best = D_8012097C[i].life;
            chosen = &D_8012097C[i];
        }
    }
    chosen->life = 0x1E;
    chosen->pos = obj->pos;
    chosen->size = obj->size;
    *(s32 *)&chosen->color = *(s32 *)&color;
    chosen->speed = 0x100000;
    chosen->radius = 0;
    chosen->param = param;
    chosen->color.cd = 0x2E;
}
