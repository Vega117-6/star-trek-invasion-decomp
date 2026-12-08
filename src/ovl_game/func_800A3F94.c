#include "common.h"
/** Script_Cmd_MoveShipLocal @ 0x800A3F94 (GAME.OVL) [confirmed]
 * Cmd 95, 4 args: if ship a0 is alive, adds to Obj+0x14/18/1c a1*column0 + a2*column1 + a3*column2 (>>12) of the
 * matrix +0x10c: movement in the ship's local frame. 0 uses in the DSMs.
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x10C - 0x20];
    s16 m[9];
} Ship;

typedef struct Obj {
    u8 pad0[0x1C];
    Ship *ship;
} Obj;

extern s32 Ai_IsPlacedObjectAlive(Obj *obj, s32 *args);

s32 Script_Cmd_MoveShipLocal(void *ctx, s32 *args) {
    Obj *obj;
    s32 fx, fy, fz;
    Ship *s;

    obj = (Obj *)*args;
    args++;
    fx = *args;
    args++;
    fy = *args;
    fz = args[1];
    if (Ai_IsPlacedObjectAlive(obj, args)) {
        s = obj->ship;
        s->x += (s->m[0] * fx) >> 12;
        s->y += (s->m[3] * fx) >> 12;
        s->z += (s->m[6] * fx) >> 12;
        s->x += (s->m[1] * fy) >> 12;
        s->y += (s->m[4] * fy) >> 12;
        s->z += (s->m[7] * fy) >> 12;
        s->x += (s->m[2] * fz) >> 12;
        s->y += (s->m[5] * fz) >> 12;
        s->z += (s->m[8] * fz) >> 12;
    }
    return 1;
}
