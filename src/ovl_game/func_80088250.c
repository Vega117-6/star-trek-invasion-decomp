/** Debris_UpdateDrift @ 0x80088250 (GAME.OVL) [confirmed]
 * Verified: counter +0xB8; after 300 frames (0x12D), if the debris is out of range of player 0 (80115ED4) and,
 * with DAT_80058dca==1, also of player 1 (80115ED8), calls +0x50 (Debris_ExplodeChunk); otherwise integrates
 * position with velocity +0x58..+0x60 (+ drift along direction +0xAC.. * (+0x70>>8)>>12 if flag +0xFC&0x800) and
 * rotation with +0x74/+0x78 on angles +0xE and +0x12. Assigned by Ship_UpdateBreakApartController (r.95) and by
 * Ship_SpawnDebrisPieces (80089250 r.89)
 */
#include "common.h"

typedef struct Debris {
    u8 pad0[0xE];
    u16 rotX;
    u16 pad10;
    u16 rotZ;
    s32 x, y, z;
    u8 pad20[0x30];
    void (*onExpire)(struct Debris *);
    u8 pad54[4];
    s32 vx, vy, vz;
    u8 pad64[0xC];
    s32 drift;
    s32 spinX, spinZ;
    u8 pad7C[0x30];
    s32 dirX, dirY, dirZ;
    s32 age;
    u8 padBC[0x40];
    s32 flags;
} Debris;
extern s32 Debris_IsOutOfRange(s32, Debris *);
extern s32 D_80115ED4;
extern s32 D_80115ED8;
extern s16 D_80058DCA;

void Debris_UpdateDrift(Debris *d) {
    s32 drift;
    d->age++;
    if (d->age >= 0x12D) {
        if (Debris_IsOutOfRange(D_80115ED4, d) != 0
            || (D_80058DCA == 1 && Debris_IsOutOfRange(D_80115ED8, d) != 0)) {
            d->onExpire(d);
            return;
        }
    }
    d->x += d->vx;
    d->y += d->vy;
    d->z += d->vz;
    drift = d->drift;
    if (drift != 0 && (d->flags & 0x800)) {
        d->x += (d->dirX * (drift >> 8)) >> 12;
        d->y += (d->dirY * (d->drift >> 8)) >> 12;
        d->z += (d->dirZ * (d->drift >> 8)) >> 12;
    }
    d->rotX += d->spinX;
    d->rotZ += d->spinZ;
    d->age++;
}
