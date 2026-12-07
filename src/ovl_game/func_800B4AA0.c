/** Collision_StartKnockback @ 0x800B4AA0 (GAME.OVL) [confirmed]
 * Obj_Create list 3 with callback +0x48=Collision_UpdateKnockback, +0xD0=ship, +0xD4=short ship+0x164, +0xAC
 * normalized direction, +0x54 speed param_3, +0x58 decrement param_4, +0x5C accumulator; sole caller
 * Collision_ObjectVsShips (with speed distance>>2 and decrement 300).
 */
#include "common.h"

extern void *Obj_Create(s32, s32, s32, s32, s32);
extern void Math_NormalizeVector(void *, void *);
extern void Collision_UpdateKnockback(void);

typedef struct { u8 pad[0x164]; s16 id; } KSrc;
typedef struct {
    u8 pad0[0x48]; void *fn; u8 pad4c[0x54 - 0x4C];
    s32 f54, f58, f5C; u8 pad60[0xAC - 0x60];
    s32 dir[9]; KSrc *src; s32 srcId; u8 padd8[0x104 - 0xD8];
    s32 flags;
} KObj;

void Collision_StartKnockback(KSrc *src, void *dir, s32 arg2, s32 arg3) {
    KObj *obj;

    obj = Obj_Create(0, 0, 0, 0, 3);
    obj->fn = Collision_UpdateKnockback;
    obj->flags |= 1;
    Math_NormalizeVector(dir, obj->dir);
    obj->src = src;
    obj->srcId = src->id;
    obj->f54 = arg2;
    obj->f58 = arg3;
    obj->f5C = 0;
}
