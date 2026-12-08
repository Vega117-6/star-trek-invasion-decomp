#include "common.h"
/** Ai_SpawnVentedDebris @ 0x800A90E0 (GAME.OVL) [confirmed]
 * Obj_Create model 8011A18E at the ship position plus rotated/scaled offset (obj+0xD), flag +0xFC |= 0x12000,
 * and motion with Obj_StartDrift.
 */

typedef struct Debris {
    u8 pad0[0xD];
    s8 scale;
    u8 pad1[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[0xFC - 0x20];
    u32 flags;
} Debris;

typedef struct Src {
    u8 pad0[0xD];
    s8 scale;
    u8 pad1[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[0x10C - 0x20];
    u8 matrix[1];
} Src;

extern s16 D_8011A18E;
extern Debris *Obj_Create(s32, s32, s32, s32, s32);
extern void ApplyMatrixLV(void *, void *, s32 *);
extern void Obj_StartDrift(void *, s32, s32, s32, s32, s32);

void Ai_SpawnVentedDebris(Src *src, void *vec, s32 a2, s32 a3, s32 a4) {
    s32 v[3];
    Debris *o;
    s32 n;

    o = Obj_Create(D_8011A18E, src->x, src->y, src->z, 1);
    o->scale = -2;
    o->flags |= 0x12000;
    ApplyMatrixLV(src->matrix, vec, v);
    if (src->scale >= 0) {
        v[0] <<= src->scale;
        v[1] <<= src->scale;
        v[2] <<= src->scale;
    } else {
        v[0] >>= __builtin_abs(src->scale);
        v[1] >>= __builtin_abs(src->scale);
        v[2] >>= __builtin_abs(src->scale);
    }
    o->x += v[0];
    o->y += v[1];
    o->z += v[2];
    Obj_StartDrift(o, a2, a3, a4, 0x100, 0x4B0);
}
