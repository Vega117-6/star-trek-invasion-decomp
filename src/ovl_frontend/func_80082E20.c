#include "common.h"
/** DualVessel_ShowName @ 0x80082E20 (FRONTEND.OVL) [confirmed]
 * Read: slides the two name widgets (table 0x80093D88) showing the current ship's name; counter +0x12 += 2.
 */

typedef struct NameObj {
    u8 pad0[4];
    s32 yOffset;
    u8 pad8[0x10];
    s32 value;
    s16 height;
} NameObj;

typedef struct NameSub {
    u8 pad0[0x10];
    NameObj *obj;
} NameSub;

typedef struct NameFlags {
    u8 pad0[4];
    u16 flags;
} NameFlags;

typedef struct NameEntry {
    u8 pad0[0xC];
    void *sub;
    u8 pad10[0];
} NameEntry;

typedef struct NameSlot {
    u8 pad0[0xC];
    NameSub *sub;
} NameSlot;

typedef struct NameScreen {
    u8 pad0[4];
    u8 *slots;
} NameScreen;

typedef struct NameState {
    u8 pad0[4];
    s32 *table;
    u8 pad8[0xA];
    u8 counter;
} NameState;

extern s32 D_80093D88[];
extern s32 D_80093D8C[];
extern s16 D_80093D24[][24];

void DualVessel_ShowName(NameScreen *screen, NameState *state, s32 side, s32 value) {
    NameObj *obj;
    NameFlags *w;
    s32 *t;

    obj = ((NameSlot *)(screen->slots + D_80093D88[side * 2] * 16))->sub->obj;
    obj->value = value;
    obj->yOffset = (13 - obj->height) << 16;
    obj = ((NameSlot *)(screen->slots + D_80093D8C[side * 2] * 16))->sub->obj;
    obj->value = value;
    obj->yOffset = (obj->height - 13) << 16;
    state->counter += 2;
    t = state->table;
    w = *(NameFlags **)(screen->slots + D_80093D24[t[side + 2]][side] * 16 + 0xC);
    w->flags |= 2;
    w = *(NameFlags **)(screen->slots + D_80093D24[t[side + 4]][side] * 16 + 0xC);
    w->flags &= ~2;
}
