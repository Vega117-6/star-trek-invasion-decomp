/** Borg_EndCoreBattle @ 0x80109948 (GAME.OVL) [confirmed]
 * Called by Borg_UpdateState5/State8: Borg_DestroyRingPods, restores default draw and update 80030514 on
 * 5CC/5C8, clears 0x10000 from +0xFC, Snd_StopWarbleLoop.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Borg_DestroyRingPods(void);
extern void Callback_Nop(void);
void Snd_StopWarbleLoop(void *game, void *cb);
extern void *D_80117144;

void Borg_EndCoreBattle(void) {
    void *game;

    Borg_DestroyRingPods();
    game = D_80117144;
    FIELD(FIELD(game, void *, 0x5CC), void *, 0x40) = (void *)Callback_Nop;
    FIELD(FIELD(game, void *, 0x5CC), u32, 0xFC) &= 0xFFFEFFFF;
    FIELD(FIELD(game, void *, 0x5C8), void *, 0x40) = (void *)Callback_Nop;
    FIELD(FIELD(game, void *, 0x5C8), u32, 0xFC) &= 0xFFFEFFFF;
    FIELD(FIELD(game, void *, 0x5C8), void *, 0x48) = (void *)Callback_Nop;
    Snd_StopWarbleLoop(game, (void *)Callback_Nop);
}
