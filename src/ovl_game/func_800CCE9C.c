/** Snd_UpdateBorgAmbience @ 0x800CCE9C (GAME.OVL) [confirmed]
 * Read: object callback; when the timer expires plays a random sound (table 0x80117118) at a random point within
 * +-4000 of the player.
 */
#include "common.h"

s32 Math_RandRange(s32, s32);
void Snd_PlayAtPosition(s32 *, s32);
extern s16 D_80117118[];
extern void *D_80115ED4;
extern s32 D_8005695C;

typedef struct {
    u8 pad[0x54];
    s32 timer;
} Borg;

void Snd_UpdateBorgAmbience(Borg *self) {
    s32 pos[3];
    s32 rnd;

    if (self->timer <= 0) {
        pos[0] = *(s32 *)((u8 *)D_80115ED4 + 0x14) + Math_RandRange(-0xFA0, 0xFA0);
        pos[1] = *(s32 *)((u8 *)D_80115ED4 + 0x18) + Math_RandRange(-0xFA0, 0xFA0);
        pos[2] = *(s32 *)((u8 *)D_80115ED4 + 0x1C) + Math_RandRange(-0xFA0, 0xFA0);
        rnd = ((s32)-D_8005695C >> 3) ^ (D_8005695C << 5);
        D_8005695C = rnd;
        Snd_PlayAtPosition(pos, D_80117118[(rnd & 0x7FFFFFFF) % 4]);
        self->timer = Math_RandRange(0, 0x1E);
    } else {
        self->timer--;
    }
}
