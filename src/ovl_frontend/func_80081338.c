/** DualAiMenu_CloseRow @ 0x80081338 (FRONTEND.OVL) [confirmed]
 * Partly read: inverse of OpenRow, takes out the 3 rows and panel 0x108.
 */
#include "common.h"

typedef struct Child {
    u8 pad0[4];
    s32 x;      /* 0x04 */
    u8 pad8[8];
    s32 y;      /* 0x10 */
    u8 pad14[4];
    s32 z;      /* 0x18 */
    s16 baseX;  /* 0x1C */
    s16 baseY;  /* 0x1E */
} Child;

typedef struct Item {
    u8 pad0[4];
    u16 flags;  /* 0x04 */
    u8 pad6[10];
    Child *child; /* 0x10 */
    u8 pad14[8];
    s16 baseX;  /* 0x1C */
    s16 baseY;  /* 0x1E */
} Item;

typedef struct Slot {
    u8 pad0[12];
    Item *item; /* 0x0C */
} Slot;

typedef struct Menu {
    u8 pad0[4];
    Slot *slots; /* 0x04 */
} Menu;

typedef struct State {
    u8 pad0[0x12];
    u8 rows;    /* 0x12 */
} State;
extern s16 D_80093CA0[];

void DualAiMenu_CloseRow(Menu *menu, State *state) {
    Item *item;
    Child *child;
    s16 *idx;
    s32 z;
    s32 i;

    idx = D_80093CA0;
    z = 0;
    for (i = 0; i != 3; i++) {
        idx--;
        item = menu->slots[*idx].item;
        item->flags |= 1;
        child = item->child;
        idx--;
        child->z = z;
        child->x = child->baseX << 16;
        item = menu->slots[*idx].item;
        item->flags |= 1;
        child = item->child;
        z += 6;
        child->z = z;
        z += 6;
        child->y = child->baseY << 16;
    }
    item = menu->slots[0x108].item;
    item->flags |= 1;
    {
    Child *tail;
    tail = item->child;
    tail->z = z;
    tail->y = 0;
    tail->x = 0;
    }
    state->rows += 7;
}
