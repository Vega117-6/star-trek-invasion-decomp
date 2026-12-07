/** Snd_UpdateAmbientExplosions @ 0x800CCCB8 (GAME.OVL) [confirmed]
 * Read: object callback; when the timer +0x54 expires plays with Snd_PlayAtPosition a large explosion at a
 * random position within +-4000 of the player, then a small one with random timer 0..30.
 */
#include "common.h"

s32 Math_RandRange(s32 lo, s32 hi);
s32 Snd_PickExplosionLarge(void);
s32 Snd_PickExplosionSmall(void);
void Snd_PlayAtPosition(s32 *pos, s32 snd);
extern u8 *D_80115ED4;

void Snd_UpdateAmbientExplosions(u8 *self) {
    s32 pos[3];
    s32 t;

    t = *(s32 *)(self + 0x54);
    if (t <= 0) {
        pos[0] = *(s32 *)(D_80115ED4 + 0x14) + Math_RandRange(-0xFA0, 0xFA0);
        pos[1] = *(s32 *)(D_80115ED4 + 0x18) + Math_RandRange(-0xFA0, 0xFA0);
        pos[2] = *(s32 *)(D_80115ED4 + 0x1C) + Math_RandRange(-0xFA0, 0xFA0);
        Snd_PlayAtPosition(pos, Snd_PickExplosionLarge());
        *(s32 *)(self + 0x54) = Math_RandRange(0, 0x1E);
    } else {
        *(s32 *)(self + 0x54) = t - 1;
    }
    t = *(s32 *)(self + 0x58);
    if (t <= 0) {
        pos[0] = *(s32 *)(D_80115ED4 + 0x14) + Math_RandRange(-0xFA0, 0xFA0);
        pos[1] = *(s32 *)(D_80115ED4 + 0x18) + Math_RandRange(-0xFA0, 0xFA0);
        pos[2] = *(s32 *)(D_80115ED4 + 0x1C) + Math_RandRange(-0xFA0, 0xFA0);
        Snd_PlayAtPosition(pos, Snd_PickExplosionSmall());
        *(s32 *)(self + 0x58) = Math_RandRange(0, 0x1E);
        return;
    }
    *(s32 *)(self + 0x58) = t - 1;
}
