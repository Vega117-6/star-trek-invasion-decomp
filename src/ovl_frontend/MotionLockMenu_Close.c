#include "common.h"
/** MotionLockMenu_Close @ 0x8007B860 (FRONTEND.OVL) [confirmed]
 * Read: exit animations of the screen 6 widgets (offsets 0x96C..0x99C) with counter +0x12; called from
 * Screen_MotionLock_Handler.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void MotionLockMenu_Close(void *arg0, u8 *arg1) {
    void *a2;
    void *a3;

    a2 = FIELD(FIELD(arg0, void *, 4), void *, 0x99C);
    a3 = FIELD(a2, void *, 0x10);
    FIELD(a2, u16, 4) |= 1;
    FIELD(a3, s32, 0x18) = 0;
    FIELD(a3, s32, 4) = -FIELD(a3, s16, 0x1C) << 16;
    arg1[0x12]++;

    a2 = FIELD(FIELD(arg0, void *, 4), void *, 0x97C);
    a3 = FIELD(a2, void *, 0x10);
    FIELD(a2, u16, 4) |= 1;
    FIELD(a3, s32, 0x18) = 0xA;
    FIELD(a3, s32, 4) = -FIELD(a3, s16, 0x1C) << 16;
    arg1[0x12]++;

    a2 = FIELD(FIELD(arg0, void *, 4), void *, 0x98C);
    a3 = FIELD(a2, void *, 0x10);
    FIELD(a2, u16, 4) |= 1;
    FIELD(a3, s32, 0x18) = 0xA;
    FIELD(a3, s32, 4) = -FIELD(a3, s16, 0x1C) << 16;
    arg1[0x12]++;

    a2 = FIELD(FIELD(arg0, void *, 4), void *, 0x96C);
    FIELD(a2, u16, 4) |= 1;
    a3 = FIELD(a2, void *, 0x10);
    FIELD(a3, s32, 0x18) = 0x14;
    FIELD(a3, s32, 4) = 0;
    FIELD(a3, s32, 0x10) = 0;
    arg1[0x12]++;
}
