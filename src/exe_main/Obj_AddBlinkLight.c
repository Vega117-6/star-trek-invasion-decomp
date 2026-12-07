/** Obj_AddBlinkLight @ 0x80025624 (SLUS_009.24) [confirmed]
 * appends to the list obj+0x154 a 0x20-byte node (Mem_Alloc): +0..8 position taken from vertex param_4 of mesh
 * param_3 of slot obj+0x160 (table 0x8005C4D8, 8 bytes per vertex), scaled by shift obj+0xD; +0xC colour
 * param_2; +0x10 next; +0x14=0x3C; +0x16 delay Math_RandRange(0,30); +0x18=0x14A; +0x1C max intensity
 * param_5<<8; only caller Weapon_InitProjectileEntity.
 */
#include "common.h"

typedef struct Light {
    s32 x, y, z;
    s32 pos;
    struct Light *next;
    u16 timer;
    u16 phase;
    u16 c;
    u16 d;
    u16 intensity;
} Light;
typedef struct { s8 pad0[0xD]; s8 shift; u8 pad1[0x146]; Light *lights; u8 pad2[0x8]; s16 model; } Obj;
typedef struct { s16 x, y, z, pad; } Vec16;
typedef struct { Vec16 *vecs; } Frames;
typedef struct { Frames *frames; s32 pad; } Table;
typedef struct { s16 first; u8 pad[98]; } ModelInfo;
extern ModelInfo D_8005C9F8[];
extern Table D_8005C4D8[];
void *Mem_Alloc(s32 size);
s32 Math_RandRange(s32 lo, s32 hi);

void Obj_AddBlinkLight(Obj *obj, s32 pos, s32 a, s32 b, s32 intensity) {
    Light *l;
    Light *tail;
    Vec16 *v;
    s32 shift;
    if (obj->lights == 0) {
        l = obj->lights = Mem_Alloc(0x20);
    } else {
        tail = obj->lights;
        while (tail->next != 0) {
            tail = tail->next;
        }
        l = tail->next = Mem_Alloc(0x20);
    }
    l->pos = pos;
    l->next = 0;
    l->d = 0;
    l->intensity = intensity << 8;
    l->c = 0x14A;
    l->phase = Math_RandRange(0, 30);
    l->timer = 0x3C;
    v = D_8005C4D8[D_8005C9F8[obj->model].first + a].frames->vecs + b;
    shift = obj->shift;
    if (shift >= 0) {
        l->x = v->x << shift;
        l->y = v->y << obj->shift;
        l->z = v->z << obj->shift;
    } else {
        l->x = v->x >> __builtin_abs(shift);
        l->y = v->y >> __builtin_abs(obj->shift);
        l->z = v->z >> __builtin_abs(obj->shift);
    }
}
