#include "common.h"
/** Ai_UpdateDebrisVenting @ 0x800A8F28 (GAME.OVL) [confirmed]
 * Update of the debris vent: every obj+0x58 frames (first after +0x5C), obj+0x54 times, Ai_SpawnVentedDebris
 * along an axis of the ship with random direction; then closes.
 */

typedef struct Vec4 {
    s32 a, b, c, d;
} Vec4;

typedef struct Vent {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[0x10C - 0xD];
    s16 vx;
    u8 pad2[0x112 - 0x10E];
    s16 vy;
    u8 pad3[0x118 - 0x114];
    s16 vz;
} Vent;

typedef struct Venter {
    u8 pad0[0x4C];
    void (*onDone)(struct Venter *);
    u8 pad1[0x54 - 0x50];
    s32 count;
    s32 delayReload;
    s32 delay;
    s32 speed;
    s32 lifetime;
    u8 pad2[0xD0 - 0x68];
    Vent *vent;
} Venter;

extern Vec4 D_8006C8AC;
extern s32 rand(void);
extern s32 Math_RandRange(s32, s32);
extern s32 Math_RandRangeSigned(s32, s32);
extern void Ai_SpawnVentedDebris(Vent *, Vec4 *, s32 *, s32, s32);

void Ai_UpdateDebrisVenting(Venter *self) {
    s32 vel[3];
    Vec4 color;
    Vent *vent;
    s32 t;

    color = D_8006C8AC;
    vent = self->vent;
    if (vent->active == 0) {
        goto done;
    }
    if (--self->delay > 0) {
        return;
    }
    vel[0] = vent->vx;
    vel[1] = vent->vy;
    vel[2] = vent->vz;
    if (rand() & 1) {
        vel[0] = -vel[0];
        vel[1] = -vel[1];
        vel[2] = -vel[2];
    }
    vel[0] += Math_RandRangeSigned(100, 600);
    vel[1] += Math_RandRangeSigned(100, 600);
    vel[2] += Math_RandRangeSigned(100, 600);
    t = self->lifetime + Math_RandRange(-(self->lifetime >> 1), self->lifetime >> 1);
    Ai_SpawnVentedDebris(vent, &color, vel, self->speed + Math_RandRange(-(self->speed >> 3), self->speed >> 1), t);
    if (--self->count > 0) {
        goto reload;
    }
done:
    self->onDone(self);
    return;
reload:
    self->delay = self->delayReload;
}
