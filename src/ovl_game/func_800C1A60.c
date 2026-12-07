/** Ai_InitScriptedFireObject @ 0x800C1A60 (GAME.OVL) [confirmed]
 * Read: obj+0x60 = slot+0xC (arg2 = number of shots), obj+0x5C and obj+0x64 = slot+0x10 (arg3 = period in
 * frames, minimum 1), ship +0xD8 = target forced from slot+0x14 (arg4, -1 = none), update
 * Ai_UpdateScriptedFireObject, then Ai_FinishOrder: the arguments are shots (arg2) and period (arg3), not the
 * reverse as written in game_b_r2.md.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Ai_FinishOrder(void *order);
extern void Ai_UpdateScriptedFireObject(void);

void Ai_InitScriptedFireObject(void *arg0, void *arg1, void *arg2, void *arg3) {
    void *target;
    s32 value;
    s32 speed;

    FIELD(arg2, void *, 0xD0) = arg1;
    speed = FIELD(arg1, s16, 0x164);
    FIELD(arg2, void *, 0x48) = (void *)Ai_UpdateScriptedFireObject;
    FIELD(arg2, s32, 0xD4) = speed;
    FIELD(arg3, s32, 0xC) = FIELD(arg0, s32, 0xC);
    value = FIELD(arg0, s32, 0x10);
    FIELD(arg3, s32, 0x8) = value;
    FIELD(arg3, s32, 0x10) = value;
    target = FIELD(arg0, void *, 0x14);
    if (target != (void *)-1) {
        FIELD(arg1, s32, 0xD8) = FIELD(target, s32, 0x1C);
    }
    if (FIELD(arg3, s32, 0x10) == 0) {
        FIELD(arg3, s32, 0x10) = 1;
        FIELD(arg3, s32, 0x8) = 1;
    }
    Ai_FinishOrder(arg1);
}
