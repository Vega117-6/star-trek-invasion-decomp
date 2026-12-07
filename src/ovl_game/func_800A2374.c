/** Script_ExplodeOrRemoveShip @ 0x800A2374 (GAME.OVL) [confirmed]
 * Callback for cmd 36: args [mode, notify]. If the ship is alive: notify!=0 -> Mission_OnShipDestroyed (event 1
 * Destroyed Trigger); mode 1 -> Obj+0x50 (death with explosion, Ship_OnDestroyed), otherwise Obj+0x4c (silent
 * removal). The old note had the arguments swapped.
 */
#include "common.h"

extern s32 Ai_IsPlacedObjectAlive(void *);
extern void Mission_OnShipDestroyed(void *, void *, s32);

s32 Script_ExplodeOrRemoveShip(void *arg0, s32 *arg1) {
    s32 mode;
    s32 explode;
    u8 *ctx;
    void (*fn)(void *);

    mode = arg1[0];
    explode = arg1[1];
    if (Ai_IsPlacedObjectAlive(arg0) != 0) {
        if (explode != 0) {
            Mission_OnShipDestroyed(arg0, arg0, 0);
        }
        if (mode == 1) {
            ctx = *(u8 **)((u8 *)arg0 + 0x1C);
            fn = *(void (**)(void *))(ctx + 0x50);
        } else {
            ctx = *(u8 **)((u8 *)arg0 + 0x1C);
            fn = *(void (**)(void *))(ctx + 0x4C);
        }
        fn(ctx);
    }
    return 1;
}
