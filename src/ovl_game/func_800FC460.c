/** Vortex_AttachParticles @ 0x800FC460 (GAME.OVL) [confirmed]
 * Picks the last free slot (+8==0) of the 3 at 0x8011E908, binds it to the object (+0x9C, slot+8 = object),
 * writes slot+2 = 0x8A particles, slot+4 = param_3 (0 well, 1 weapon), zeroes the phases (+6 of each 8-byte
 * particle from slot+0xC) and sets the destructor +0x4C; param_2 unused; callers Hazard_CreateGravityWell and
 * Weapon_FireChargedType10Phaser.
 */
#include "common.h"

typedef struct VortexParticle {
    s16 x;
    s16 y;
    s16 z;
    s16 life;
} VortexParticle;

typedef struct VortexHost {
    s16 frame;          /* 0x00 */
    s16 count;          /* 0x02 */
    s16 param;          /* 0x04 */
    s16 pad06;
    void *owner;        /* 0x08 */
    VortexParticle particles[(0x684 - 0xC) / 8]; /* 0x0C */
} VortexHost;

typedef struct VortexOwner {
    u8 pad00[0x4C];
    void (*destroy)(void); /* 0x4C */
    u8 pad50[0x9C - 0x50];
    VortexHost *host;   /* 0x9C */
} VortexOwner;

extern VortexHost D_8011E908[];
extern void Vortex_DestroyParticleHost(void);

void Vortex_AttachParticles(VortexOwner *owner, s32 arg1, s16 arg2) {
    VortexHost *slot = NULL;
    VortexParticle *p;
    s32 i;
    s32 count = 0x8A;

    for (i = 0; i < 3; i++) {
        if (D_8011E908[i].owner == NULL) {
            slot = &D_8011E908[i];
        }
    }
    if (count >= 0x8B) {
        count = 0x8A;
    }
    if (slot != NULL) {
        owner->host = slot;
        slot->owner = owner;
        slot->frame = 0;
        slot->count = count;
        slot->param = arg2;
        owner->destroy = Vortex_DestroyParticleHost;
        p = slot->particles;
        for (i = 0; i < slot->count; i++) {
            p->life = 0;
            p++;
        }
    }
}
