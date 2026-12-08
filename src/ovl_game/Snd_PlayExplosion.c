#include "common.h"
/** Snd_PlayExplosion @ 0x800CC83C (GAME.OVL) [confirmed]
 * Read in part: chooses by size (<-1 tiny, -1..0 small, >=1 large/huge) random sounds with Snd_PickExplosion*
 * and plays or queues them; many callers (damage, debris, script).
 */

s32 Math_RandRange(s32 lo, s32 hi);
s32 Snd_PickExplosionHuge();
s32 Snd_PickExplosionLarge();
s32 Snd_PickExplosionSmall();
s32 Snd_PickExplosionTiny();
void Snd_Play(s32 id, s32 vol);
void Snd_PlayAtPosition(s32 pos, s32 id);
void Snd_QueueDelayed(s32 delay, s32 id, s32 pos, s32 flag);
void Snd_PlayExplosion(s32 pos, s32 size) {
    s32 id;
    s32 delay;
    if (size >= 4) {
        id = Snd_PickExplosionLarge();
        Snd_Play(id, 0xF);
        Snd_PlayAtPosition(pos, id);
        id = Snd_PickExplosionHuge();
        delay = Math_RandRange(0, 0xF);
        Snd_QueueDelayed(delay, Snd_PickExplosionHuge(), pos, 1);
        delay = Math_RandRange(0xF, 0x1E);
        Snd_QueueDelayed(delay, Snd_PickExplosionHuge(), pos, 1);
        delay = Math_RandRange(0, 0xF);
        Snd_QueueDelayed(delay, Snd_PickExplosionLarge(), pos, 1);
        delay = Math_RandRange(0xF, 0x1E);
        Snd_QueueDelayed(delay, Snd_PickExplosionLarge(), pos, 1);
    } else if (size > 0) {
        id = Snd_PickExplosionLarge();
        delay = Math_RandRange(0, 7);
        Snd_QueueDelayed(delay, Snd_PickExplosionLarge(), pos, 1);
        delay = Math_RandRange(7, 0xF);
        Snd_QueueDelayed(delay, Snd_PickExplosionLarge(), pos, 1);
    } else if (size >= -1) {
        id = Snd_PickExplosionSmall();
        delay = Math_RandRange(0, 5);
        Snd_QueueDelayed(delay, Snd_PickExplosionSmall(), pos, 1);
    } else {
        id = Snd_PickExplosionTiny();
        delay = Math_RandRange(0, 5);
        Snd_QueueDelayed(delay, Snd_PickExplosionTiny(), pos, 1);
    }
    Snd_Play(id, 0xF);
    Snd_PlayAtPosition(pos, id);
}
