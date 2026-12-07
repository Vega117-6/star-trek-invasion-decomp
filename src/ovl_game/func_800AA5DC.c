/** Ai_OrderFireByMode @ 0x800AA5DC (GAME.OVL) [confirmed]
 * Renamed (name swapped with order 41): order 27 writes obj+0x54 = -1 and obj+0x58 = arg1, and
 * Ai_UpdateScriptedFireObject reads obj+0x58 as the FIRE MODE (0..7, see the line for
 * Ai_UpdateScriptedFireObject); arg2 = shots, arg3 = period, arg4 = forced target (Ai_InitScriptedFireObject).
 */
#include "common.h"

typedef struct Fx { u8 pad[0x54]; s32 a; s32 b; } Fx;
extern s32 Ai_IsPlacedObjectAlive(void *);
extern Fx *Obj_Create(s32, s32, s32, s32, s32);
extern void Ai_InitScriptedFireObject(void *, s32, void *, void *);
void Ai_OrderFireByMode(u8 *order) {
    u8 *placed;
    Fx *fx;
    s32 handle;
    placed = *(u8 **)(order + 4);
    if (Ai_IsPlacedObjectAlive(placed)) {
        handle = *(s32 *)(placed + 0x1C);
        fx = Obj_Create(0, 0, 0, 0, 1);
        fx->a = -1;
        fx->b = *(s32 *)(order + 8);
        Ai_InitScriptedFireObject(order, handle, fx, (u8 *)fx + 0x54);
    }
}
