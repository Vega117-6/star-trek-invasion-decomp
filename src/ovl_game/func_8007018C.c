/** Pad_Update @ 0x8007018C (GAME.OVL) [confirmed]
 * Read: Pad_Read, copies buttons (0x80056BC0/BC4) to the GAME pad states (0x8011A108/134), updates the random
 * seed if a button is pressed, Pad_UpdateRepeat for the two players; called by Game_Main and the pause menus.
 */
#include "common.h"

extern void Pad_Read(void);
extern void Pad_UpdateRepeat(s32 *pad, u8 *table);

extern s32 D_8011A108[];
extern s32 D_8011A10C;
extern s32 D_8011A110;
extern s32 D_8011A114;
extern s32 D_8011A138;
extern s32 D_8011A13C;
extern s32 D_8011A140;
extern s32 *D_8011A168;
extern s32 *D_8011A16C;
extern s32 D_8011A180;
extern s32 D_80056BC0;
extern s32 D_80056BC4;
extern s32 D_80056BA4;
extern s32 D_80056BA8;
extern s32 D_8005695C;
extern u8 D_8005BDA8[];
extern s16 D_80058DCA;
extern s16 D_80058DD0;
extern s32 *D_80058C9C;
extern s32 D_8005BD10;

void Pad_Update(void) {
    s32 cur0;
    s32 cur1;
    s32 pressed0;
    s32 held;
    s32 old0;
    s32 old1;
    s32 oldPressed0;
    s32 oldHeld;
    s32 seed;
    s32 *pad1;

    Pad_Read();
    cur0 = D_8011A108[0];
    cur1 = D_8011A108[11];
    old0 = D_80056BC0;
    old1 = D_80056BC4;
    oldPressed0 = D_8011A110;
    oldHeld = D_8011A13C;
    pressed0 = D_80056BA4;
    held = D_80056BA8;
    pad1 = &D_8011A108[11];
    D_8011A168 = D_8011A108;
    D_8011A16C = pad1;
    D_8011A10C = cur0;
    D_8011A138 = cur1;
    D_8011A108[0] = old0;
    D_8011A108[11] = old1;
    D_8011A114 = oldPressed0;
    D_8011A140 = oldHeld;
    D_8011A110 = pressed0;
    D_8011A13C = held;
    if (pressed0 != 0) {
        s32 next;
        seed = D_8005695C;
        next = (-seed >> 3) ^ (seed << 5);
        D_8005695C = next;
        D_8011A180 = next & 0x7FFFFFFF;
    }
    Pad_UpdateRepeat(D_8011A108, D_8005BDA8);
    if (D_80058DCA == 2) {
        Pad_UpdateRepeat(pad1, D_8005BDA8 + 0x1C0);
    }
    D_80058C9C = D_8011A108;
    if (D_80058DD0 != 0 && D_8011A110 != 0) {
        D_8005BD10 = 10;
    }
}
