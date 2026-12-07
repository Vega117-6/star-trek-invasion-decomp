/** Ai_StartEvade @ 0x800BFD18 (GAME.OVL) [confirmed]
 * For capitals sets obj+0x104|0x2000; if param_4 != 0 and a capital is nearby (Ai_FindNearbyCapitalShip) flies
 * toward an avoidance point around it (Ai_ComputeAvoidPoint), otherwise Ai_SetEvadeWaypoint far from the threat
 * at distance radius<<param_3. Callers Ai_ChooseEvasion and Ai_UpdateCombat.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void *Ai_FindNearbyCapitalShip(void *);
extern void Ai_StartAvoidance(void *, void *, s32);
extern s32 Ai_ComputeAvoidPoint(void *, void *, s32, s32, void *, s32);
extern s32 Ai_SetEvadeWaypoint(void *, s32 *, s32, s32);
extern s32 Vec3_Sub(s32 *, void *, void *);

void Ai_StartEvade(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 delta[3];
    void *target;

    if (FIELD(arg0, s32, 0xFC) & 0x100000) {
        FIELD(arg0, s32, 0x104) = FIELD(arg0, s32, 0x104) | 0x2000;
    }
    if (arg3 != 0) {
        target = Ai_FindNearbyCapitalShip(arg0);
        if (target != NULL) {
            Ai_StartAvoidance(arg0, target, 0x3C);
            Ai_ComputeAvoidPoint(arg0, target, 0, 0, (u8 *)FIELD(arg0, void *, 0) + 0x128, FIELD(target, s32, 0xF8) << 3);
            return;
        }
        Vec3_Sub(delta, (u8 *)arg0 + 0x14, (u8 *)arg1 + 0x14);
    } else {
        Vec3_Sub(delta, (u8 *)arg1 + 0x14, (u8 *)arg0 + 0x14);
    }
    Ai_SetEvadeWaypoint(arg0, delta, FIELD(arg0, s32, 0xF8) << arg2, 0x3FF);
}
