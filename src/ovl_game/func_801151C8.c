#include "common.h"
/** Arena_CreateBoundary @ 0x801151C8 (GAME.OVL) [confirmed]
 * Obj_Create with callback +0x40=80114FF8, center rounded to multiples of 22000 in +0x54/+0x58/+0x5C, half-side
 * rounded in +0x64 and param_2-0x8000 in +0x68, pointer saved in 80121198; sole caller Versus_SetArenaRadius
 * 800CB014 (command 60 SetArenaBoundary, radius*3000).
 */

typedef struct {
    u8 pad0[0x40];
    void (*update)();
    u8 pad44[0x10];
    s32 x;
    s32 y;
    s32 z;
    s32 pad60;
    s32 radius;
    s32 inner;
} BoundaryObj;

extern BoundaryObj *Obj_Create(s32, s32, s32, s32, s32);
extern BoundaryObj *D_80121198;
extern void func_80114FF8();
void Arena_CreateBoundary(s32 *pos, s32 radius) {
    BoundaryObj *o;
    o = Obj_Create(0, 0, 0, 0, 1);
    o->update = func_80114FF8;
    o->x = pos[0] / 22000 * 22000;
    o->y = pos[1] / 22000 * 22000;
    D_80121198 = o;
    o->z = pos[2] / 22000 * 22000;
    o->radius = radius / 22000 * 22000;
    o->inner = radius - 0x8000;
}
