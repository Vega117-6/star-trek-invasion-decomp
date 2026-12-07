/** Borg_UpdateClearPartFlagsTimer @ 0x800D21A8 (GAME.OVL) [confirmed]
 * Callback +0x48 created by 800d2368 with timer +0xb8=0x3c: at 60 frames zeroes bits 0 and 1 of the part records
 * (stride 0x10, offsets 0x10..0x40 and 0x60) of ship +0x5c4 (+0x144), sets bit 0 of +0x50 and Obj_Destroy;
 * meaning of the bits not verified.
 */
#include "common.h"

typedef struct Parts {
    u8 pad0[0x144];
    u32 *flags;
} Parts;
typedef struct Owner {
    u8 pad0[0x5C4];
    Parts *parts;
} Owner;
typedef struct Borg {
    u8 pad0[0xB8];
    s32 timer;
} Borg;
extern Owner *D_80117144;
void Obj_Destroy(void *obj, s32 a, void *b);

void Borg_UpdateClearPartFlagsTimer(Borg *self) {
    Owner *o;
    self->timer--;
    if (self->timer <= 0) {
        o = D_80117144;
        o->parts->flags[4] &= ~1;
        o->parts->flags[8] &= ~1;
        o->parts->flags[12] &= ~1;
        o->parts->flags[16] &= ~1;
        o->parts->flags[24] &= ~1;
        o->parts->flags[0] &= ~2;
        o->parts->flags[4] &= ~2;
        o->parts->flags[8] &= ~2;
        o->parts->flags[12] &= ~2;
        o->parts->flags[16] &= ~2;
        o->parts->flags[24] &= ~2;
        o->parts->flags[20] |= 1;
        Obj_Destroy(self, -3, self);
    }
}
