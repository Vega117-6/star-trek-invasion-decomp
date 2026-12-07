/** NamedObj_SetupImpact @ 0x800C84B4 (GAME.OVL) [confirmed]
 * Handler for the name 'IMPACT' (0x80116f80): configures four parts +0x144, resizes the model box (0x8005c9d4..)
 * and calls 0x80111f10.
 */
#include "common.h"

typedef struct Slot {
    u8 pad0[0x10];
    u32 flags;
    u8 pad1[4];
    u16 value;
    u8 pad2[4];
    s8 mode;
    u8 pad3;
} Slot;

typedef struct Obj {
    u8 pad0[0x144];
    Slot *slots;
    u8 pad1[0x160 - 0x148];
    s16 index;
} Obj;

typedef struct NamedObj {
    u8 pad0[0x1A];
    u8 type;
    u8 pad1;
    Obj *obj;
} NamedObj;

typedef struct Ship {
    u8 pad[0x3C];
    u16 hp;
    u8 pad1[0x44 - 0x3E];
} Ship;

typedef struct Entry {
    s16 a, b, c, d, e, f, g;
    u8 pad[100 - 14];
} Entry;

extern Ship *D_8011C2FC;
extern s32 D_800569EC;
extern Entry D_8005C9D4[];
void Carrier_StartController(Obj *obj);

void NamedObj_SetupImpact(NamedObj *self) {
    Obj *obj = self->obj;

    obj->slots[0].flags |= 8;
    obj->slots[0].value = D_8011C2FC[self->type].hp;
    obj->slots[0].mode = 2;
    obj->slots[1].flags |= 8;
    obj->slots[1].value = D_8011C2FC[self->type].hp;
    obj->slots[1].mode = 4;
    obj->slots[2].flags |= 8;
    obj->slots[2].value = D_8011C2FC[self->type].hp;
    obj->slots[2].mode = 6;
    obj->slots[3].flags |= 8;
    obj->slots[3].value = D_8011C2FC[self->type].hp;
    obj->slots[3].mode = 8;
    D_8005C9D4[obj->index].a = 3000;
    D_8005C9D4[obj->index].b = 5000;
    D_8005C9D4[obj->index].c = 5000;
    D_8005C9D4[obj->index].d = 5000;
    D_8005C9D4[D_800569EC].e = 0x1000000 / D_8005C9D4[D_800569EC].a;
    D_8005C9D4[D_800569EC].f = 0x1000000 / D_8005C9D4[D_800569EC].b;
    D_8005C9D4[D_800569EC].g = 0x1000000 / D_8005C9D4[D_800569EC].c;
    Carrier_StartController(obj);
}
