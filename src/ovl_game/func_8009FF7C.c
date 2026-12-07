/** Script_ApplyToShip @ 0x8009FF7C (GAME.OVL) [confirmed]
 * Counts (Script_CountAffected), then: if 8011d55c==0xff calls the callback(ship,args); otherwise
 * Ai_PushOrder(ship, type 8011d55c, args, priority 8011d574), skipping player ships (node+4 bit0) if 8011d588
 * (argc bit0 mask) is 1 and 8011e164==0.
 */
#include "common.h"

void Script_CountAffected(void);
void func_800982B4(u16 *, u8, s32, u8);
extern u8 *D_8011C29C;
extern u8 D_8011D55C;
extern u8 D_8011D574;
extern s32 D_8011D588;
extern s16 D_8011E164;

void Script_ApplyToShip(u16 *arg0, s32 arg1, void (*arg2)(u16 *, s32)) {
    u8 *entry;

    Script_CountAffected();
    if (D_8011D55C == 0xFF) {
        arg2(arg0, arg1);
        return;
    }
    entry = D_8011C29C + (*arg0 * 8);
    if (!(entry[4] & 1) || D_8011D588 == 0 || D_8011E164 != 0) {
        func_800982B4(arg0, D_8011D55C, arg1, D_8011D574);
    }
}
