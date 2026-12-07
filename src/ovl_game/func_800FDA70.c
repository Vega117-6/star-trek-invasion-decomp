/** Vortex_StunShipsInRange @ 0x800FDA70 (GAME.OVL) [confirmed]
 * Disasm: for each ship within 50000 (0xC350) without +0xFC&0x4000000 and different from the owner +0xD0 calls
 * Weapon_StunHit(0,ship) (stun 0xF0 frames, arcs 0x803030), then Fx_SpawnShockwave color 0xC09020 and
 * Snd_PlayExplosion; skips everything if 8011C36C != 0; called when state 0 of 800FDB4C expires.
 */
#include "common.h"

extern s16 D_8011C36C;
extern void *D_80059AD8[];
s32 Ship_CollectInRange(void *, s32, void **, s32);
void Weapon_StunHit(s32, void *);
void Fx_SpawnShockwave(void *, s32, s32);
void Snd_PlayExplosion(void *, s32);

void Vortex_StunShipsInRange(u8 *self) {
    s32 count;
    s32 i;
    u8 *ship;

    if (D_8011C36C == 0) {
        count = Ship_CollectInRange(self, 0xC350, D_80059AD8, 0);
        do {
            i = 0;
        } while (0);
        for (; i < count; i++) {
            ship = D_80059AD8[i];
            if (!(*(u32 *)(ship + 0xFC) & 0x04000000) && *(void **)(self + 0xD0) != ship) {
                Weapon_StunHit(0, ship);
            }
        }
        Fx_SpawnShockwave(self, 0xC09020, 1);
        Snd_PlayExplosion(self + 0x14, 1);
    }
}
