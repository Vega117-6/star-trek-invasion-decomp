/** DualVessel_HideName @ 0x80082F4C (FRONTEND.OVL) [confirmed]
 * Read: resets the position of the two name widgets of player param_3; counter +0x12 += 2.
 */
#include "common.h"

typedef struct { s32 unk0; s32 unk4; } Unk10;
typedef struct { u8 pad[0x10]; Unk10 *gfx; } Unk0C;
typedef struct { u8 pad[0xC]; Unk0C *item; } WidgetEntry;
typedef struct { s32 unk0; WidgetEntry *entries; } Widget;
typedef struct { u8 pad[0x12]; u8 state; } WidgetItem;
typedef struct { s32 left; s32 right; } NamePair;
extern NamePair D_80093D88[];
void DualVessel_HideName(Widget *w, WidgetItem *it, s32 idx) {
    w->entries[D_80093D88[idx].left].item->gfx->unk4 = 0;
    w->entries[D_80093D88[idx].right].item->gfx->unk4 = 0;
    it->state += 2;
}
