/** Script_Cmd_WarpJump @ 0x800A1E7C (GAME.OVL) [confirmed]
 * Command 27 (4 args): arg0 ship (alive), arg1 destination nav, arg2 seconds (x30), arg3 percentage of the ship
 * type's speed (+0x10): Ship_StartWarpJump(entity, arg1, arg2, speed*arg3/100). Real arg3 values 100 x74, 0 x20.
 * 98 uses/11 files.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *obj, s32 *arg);
s32 Ship_StartWarpJump(s32, s32, s32, s32);
typedef struct { u8 pad[0x10]; s32 speed; u8 pad2[0x30]; } ShipType;
extern ShipType *g_ShipTypes;
typedef struct { u8 pad[0x1A]; u8 type; u8 pad2; s32 ship; } Obj;
s32 Script_Cmd_WarpJump(s32 arg0, s32 *args) {
    s32 c; s32 b; s32 a; Obj *obj;
    obj = (Obj *)*args;
    args++;
    a = *args;
    args++;
    b = *args;
    c = args[1];
    if (Ai_IsPlacedObjectAlive(obj, args)) {
        ShipType *t = &g_ShipTypes[obj->type];
        c = (u32)(t->speed * c) / 100;
        Ship_StartWarpJump(obj->ship, a, b, c);
    }
    return 1;
}
