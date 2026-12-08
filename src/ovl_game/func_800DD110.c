#include "common.h"
/** EnergyBarrier_InitTrails @ 0x800DD110 (GAME.OVL) [confirmed]
 * First callback +0x48: 6 calls to Trail_AllocUnowned, pointer saved in obj+0x60+4*i, colors
 * +0x1c/+0x20=0x3e20a020, +0x2c/+0x30=1500000, flag +0x28|=0x30, position +8/+0xc/+0x10 = midpoint of the two
 * ships, then sets +0x48=EnergyBarrier_Update and calls it.
 */

typedef struct Trail {
    u8 pad0[4];
    s32 unk4;
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[8];
    s32 scaleX;
    s32 scaleY;
    s32 unk24;
    u16 flags;
    s16 unk2A;
    s32 width;
    s32 length;
} Trail;

typedef struct Node {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} Node;

typedef struct Barrier {
    u8 pad0[4];
    Node *a;
    Node *b;
    Trail *trails[6];
} Barrier;

typedef struct Obj {
    u8 pad0[0x48];
    void (*update)(struct Obj *);
    u8 pad4C[8];
    Barrier barrier;
} Obj;

void EnergyBarrier_Update(Obj *);
Trail *Trail_AllocUnowned(void);

void EnergyBarrier_InitTrails(Obj *obj) {
    s32 i;
    Barrier *b;

    b = &obj->barrier;
    for (i = 0; i < 6; i++) {
        b->trails[i] = Trail_AllocUnowned();
        b->trails[i]->flags |= 0x30;
        b->trails[i]->scaleX = b->trails[i]->scaleY = 0x3E20A020;
        b->trails[i]->unk2A = 0;
        b->trails[i]->unk24 = 0;
        b->trails[i]->unk4 = 0;
        b->trails[i]->width = 0x16E360;
        b->trails[i]->length = 0x16E360;
        b->trails[i]->x = (b->a->x + b->b->x) >> 1;
        b->trails[i]->y = (b->a->y + b->b->y) >> 1;
        b->trails[i]->z = (b->a->z + b->b->z) >> 1;
    }
    obj->update = EnergyBarrier_Update;
    EnergyBarrier_Update(obj);
}
