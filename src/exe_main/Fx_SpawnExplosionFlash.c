#include "common.h"
/** Fx_SpawnExplosionFlash @ 0x80026394 (SLUS_009.24) [guessed]
 * Fx_SetFlashLight(0xFFFFFF) plus Obj_Create with callback +0x40=0x80026648 (not in the decompile), sizes scaled
 * to 0x94700/camera distance, two colours with channel steps/0x25; only caller Borg_UpdateSphere. Without the
 * drawing it is not proven to be a flash.
 */

typedef struct Rgb { u8 r; u8 g; u8 b; u8 pad; } Rgb;
typedef struct Cam { u8 pad0[8]; s32 x; s32 y; s32 z; } Cam;
typedef struct FlashObj {
    u8 pad0[0xD]; s8 id; u8 pad1[0x40 - 0xE]; void *update; u8 pad2[0x54 - 0x44];
    s32 size[4]; s32 colorA; s32 colorB; u8 pad3[0xAC - 0x6C]; s32 divA[3]; s32 clear;
    u8 pad4[0xC4 - 0xBC]; s16 divB[3];
} FlashObj;
extern Cam *g_CurrentCamera[];
extern u8 func_80026648[];
extern void Fx_SetFlashLight(s32 *, s32);
extern FlashObj *Obj_Create(s32, s32, s32, s32, s32);
extern s32 Math_ApproxDistance3(s32, s32, s32);

void Fx_SpawnExplosionFlash(s32 *pos, s8 id, Rgb a, Rgb b) {
    FlashObj *o;
    s32 scale;
    s32 v;
    s32 r, g, bl;

    Fx_SetFlashLight(pos, 0xFFFFFF);
    o = Obj_Create(0, pos[0], pos[1], pos[2], 1);
    o->update = func_80026648;
    o->size[0] = 0x2600;
    o->size[1] = 0x2300;
    o->size[2] = 0xD48;
    o->id = id;
    o->size[3] = 0x56E;
    scale = 0x94700 / Math_ApproxDistance3(pos[0] - g_CurrentCamera[0]->x, pos[1] - g_CurrentCamera[0]->y, pos[2] - g_CurrentCamera[0]->z);
    o->size[0] = (o->size[0] * scale) >> 6;
    o->size[1] = (o->size[1] * scale) >> 6;
    o->size[2] = (o->size[2] * scale) >> 6;
    o->size[3] = (o->size[3] * scale) >> 6;
    o->clear = 0;
    r = a.r; g = a.g; bl = a.b;
    o->colorA = r + (g << 8) + (bl << 16);
    v = r / 37; o->divA[0] = v; if (v == 0) o->divA[0] = 1;
    v = g / 37; o->divA[1] = v; if (v == 0) o->divA[1] = 1;
    v = bl / 37; o->divA[2] = v; if (v == 0) o->divA[2] = 1;
    r = b.r; g = b.g; bl = b.b;
    o->colorB = r + (g << 8) + (bl << 16);
    o->divB[0] = r / 37; if (o->divB[0] == 0) o->divB[0] = 1;
    o->divB[1] = g / 37; if (o->divB[1] == 0) o->divB[1] = 1;
    o->divB[2] = bl / 37; if (o->divB[2] == 0) o->divB[2] = 1;
}
