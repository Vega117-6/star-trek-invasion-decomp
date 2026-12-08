#include "common.h"
/** Asteroid_InitBackdropSprites @ 0x800C5E74 (GAME.OVL) [confirmed]
 * Mem_Alloc(N*0x18) in da3c and da40=N; per entry normalized direction (x,y,z short with y within +-param_2),
 * size 1..3, random angle, rotation speed +-1..3, 4 UVs from table 80116E4C (3 entries, resource 0x129) or
 * 80116E64 (17 entries) and tone 0..15 from ratan2.
 */

typedef struct BackdropSprite {
    s16 x;
    s16 y;
    s16 z;
    s16 speedA;
    s16 phase;
    s16 speedB;
    s16 uv[4];
    s32 brightness;
} BackdropSprite;

typedef struct BackdropState {
    BackdropSprite *sprites;
    u8 pad4[0x5C];
    u16 baseU;
    u16 baseV;
} BackdropState;

typedef struct UvEntry {
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;
} UvEntry;

extern UvEntry D_80116E4C[];
extern UvEntry D_80116E64[];
extern BackdropState D_8011DA3C;
extern s32 D_8011DA40;
extern s32 g_RandomSeed;

s32 Math_RandRange(s32, s32);
s32 Math_RandRangeSigned(s32, s32);
void *Mem_Alloc(s32);
void Mem_Free(void *);
void VectorNormal(s32 *, s32 *);
s32 rand(void);
s32 ratan2(s32, s32);

void Asteroid_InitBackdropSprites(s32 count, s32 spread, s32 mode) {
    s32 vec[3];
    BackdropSprite *sprite;
    UvEntry *uv;
    s32 i;
    s32 angle;
    s32 seed;

    if (D_8011DA3C.sprites != 0) {
        Mem_Free(D_8011DA3C.sprites);
    }
    sprite = Mem_Alloc(count * 0x18);
    D_8011DA3C.sprites = sprite;
    D_8011DA40 = count;
    for (i = 0; i < count; sprite++, i++) {
        seed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        g_RandomSeed = seed;
        vec[0] = (seed & 0xFFF) - 0x800;
        vec[1] = Math_RandRange(-spread, spread);
        seed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        g_RandomSeed = seed;
        vec[2] = (seed & 0xFFF) - 0x800;
        VectorNormal(vec, vec);
        sprite->x = vec[0];
        sprite->y = vec[1];
        sprite->z = (vec[2] << 12) >> 12;
        angle = ratan2(sprite->x, sprite->z);
        if (angle >= 0) {
            sprite->brightness = angle >> 8;
        } else {
            sprite->brightness = 0xF - (angle < 0 ? -angle : angle) / 256;
        }
        if (sprite->brightness < 0) {
            sprite->brightness = 0;
        }
        if (sprite->brightness >= 0x10) {
            sprite->brightness = 0xF;
        }
        sprite->phase = rand() & 0xFFF;
        sprite->speedB = Math_RandRangeSigned(1, 3);
        sprite->speedA = Math_RandRange(1, 3);
        if (mode == 0x129) {
            uv = D_80116E4C + Math_RandRange(0, 2);
        } else {
            uv = D_80116E64 + Math_RandRange(0, 0x10);
        }
        sprite->uv[0] = D_8011DA3C.baseU + uv->u0 + ((D_8011DA3C.baseV + uv->v0) << 8);
        sprite->uv[1] = D_8011DA3C.baseU + uv->u1 + ((D_8011DA3C.baseV + uv->v0) << 8);
        sprite->uv[2] = D_8011DA3C.baseU + uv->u0 + ((D_8011DA3C.baseV + uv->v1) << 8);
        sprite->uv[3] = D_8011DA3C.baseU + uv->u1 + ((D_8011DA3C.baseV + uv->v1) << 8);
    }
}
