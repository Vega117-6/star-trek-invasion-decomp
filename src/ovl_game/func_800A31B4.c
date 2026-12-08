#include "common.h"
/** Script_Cmd_SetArenaBoundary @ 0x800A31B4 (GAME.OVL) [confirmed]
 * Cmd 60, 2 args: Versus_SetArenaRadius(position of object a0, a1*3000). Versus mode only (DEATH1-4, a1 =
 * 80/100/150). 4 uses in 4 DSMs.
 */

typedef struct ArenaVec {
    s32 vx, vy, vz, pad;
} ArenaVec;

typedef struct ArenaParent {
    u8 pad0[0x14];
    s32 pos[3];
} ArenaParent;

typedef struct ArenaObj {
    u8 pad0[0x8];
    s32 pos[3];
    u8 pad14[0x8];
    ArenaParent *parent;
} ArenaObj;

void Versus_SetArenaRadius(ArenaVec *center, s32 radius);

s32 Script_Cmd_SetArenaBoundary(void *ctx, s32 *args) {
    ArenaVec v;
    ArenaObj *obj;
    s32 radius;

    obj = (ArenaObj *)args[0];
    radius = args[1];
    if (obj->parent != NULL) {
        v.vx = obj->parent->pos[0];
        v.vy = obj->parent->pos[1];
        v.vz = obj->parent->pos[2];
    } else {
        v.vx = obj->pos[0];
        v.vy = obj->pos[1];
        v.vz = obj->pos[2];
    }
    Versus_SetArenaRadius(&v, radius * 3000);
    return 1;
}
