/** Beam_Kill @ 0x800E5900 (GAME.OVL) [confirmed]
 * If +0 != 0 calls WeaponType_OnProjectileFree(+0xC), Snd_Stop if +0xD8 != 0, zeroes +0 and queues the node in
 * 8011E470[8011E510++] (deferred removal by Beam_FlushDeadList); 15 callers (Borg, Carrier, Boss, Beam_Update*).
 */
#include "common.h"

typedef struct Beam {
    s32 active;
    u8 pad4[8];
    s32 owner;
    u8 pad10[0xC8];
    s32 sound;
} Beam;

extern void WeaponType_OnProjectileFree(s32 owner);
extern void Snd_Stop(s32 handle);
extern u8 D_8011E470;
extern s32 D_8011E510;

void Beam_Kill(Beam *beam) {
    if (beam->active != 0) {
        WeaponType_OnProjectileFree(beam->owner);
        if (beam->sound != 0) {
            Snd_Stop(beam->sound);
        }
        *(volatile s32 *)beam = 0;
        *(Beam **)(&D_8011E470 + D_8011E510 * 4) = beam;
        D_8011E510 += 1;
    }
}
