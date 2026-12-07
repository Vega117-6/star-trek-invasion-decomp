/** VibrationMenu_Close @ 0x8007B474 (FRONTEND.OVL) [confirmed]
 * Read: scans list 0x80093950 and sets bit 1 and the exit translation of the widgets; called from
 * Screen_Vibration_Handler with Triangle and after VibrationMenu_Apply.
 */
#include "common.h"

typedef struct VibAnim {
    u8 pad00[4];
    s32 field4;
    u8 pad08[8];
    s32 field10;
    u8 pad14[4];
    s32 field18;
    s16 target1C;
} VibAnim;

typedef struct VibWidget {
    u8 pad00[4];
    u16 flags;          /* 0x04 */
    u8 pad06[0xA];
    VibAnim *anim;      /* 0x10 */
} VibWidget;

typedef struct VibEntry {
    u8 pad00[0xC];
    VibWidget *widget;  /* 0x0C */
} VibEntry;

typedef struct VibMenuState {
    VibEntry entries[0x9A0 / 0x10];
    u8 pad9A0[0xC];
    VibWidget *closeWidget; /* 0x9AC */
} VibMenuState;

typedef struct VibMenu {
    u8 pad00[4];
    VibMenuState *state; /* 0x04 */
} VibMenu;

typedef struct VibCounter {
    u8 pad00[0x12];
    u8 count;           /* 0x12 */
} VibCounter;

extern s16 D_80093950[];

void VibrationMenu_Close(VibMenu *menu, VibCounter *ctr) {
    VibWidget *widget;
    VibAnim *anim;
    s32 i;

    for (i = 1; i <= D_80093950[0]; i++) {
        widget = *(VibWidget **) (D_80093950[i] * 0x10 + (u8 *) menu->state + 0xC);
        anim = widget->anim;
        widget->flags = widget->flags | 1;
        anim->field4 = (s32) (-anim->target1C) << 16;
        ctr->count = ctr->count + 1;
    }
    anim = menu->state->closeWidget->anim;
    anim->field18 = 0xA;
    anim->field4 = 0;
    anim->field10 = 0;
    ctr->count = ctr->count + 1;
}
