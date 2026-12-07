/** Weapon_TryFire @ 0x800B07B0 (GAME.OVL) [confirmed]
 * Read: sole caller Ai_FireWeaponWithSpread; if the list 8011A4C0 (link +0x60) already has a shot with id +1 ==
 * weapon id and owner +0xC == ship+0x50, it increments +0x10 of the slot and does not fire, otherwise
 * Weapon_FireAllHardpoints; then player flags 80116A1C/A20.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Weapon_FireAllHardpoints(void *, void *);
extern s32 D_80116A1C;
extern s32 D_80116A20;
extern void *D_8011A4C0;

s32 Weapon_TryFire(void *arg0, void *arg1) {
    void *var_a2;

    var_a2 = D_8011A4C0;
    while (var_a2 != NULL) {
        if ((FIELD(var_a2, u8, 1) == FIELD(arg1, s32, 8)) && (FIELD(var_a2, s32, 0xC) == FIELD(FIELD(arg0, void *, 0), s32, 0x50))) {
            FIELD(arg1, u16, 0x10) = (u16) (FIELD(arg1, u16, 0x10) + 1);
            return 0;
        }
        var_a2 = FIELD(var_a2, void *, 0x60);
    }
    var_a2 = (void *) Weapon_FireAllHardpoints(arg0, arg1);
    if ((s32) var_a2 != 0) {
        if (FIELD(arg0, s32, 0xFC) & 0x20000) {
            D_80116A1C = 1;
            return (s32) var_a2;
        }
        if (FIELD(arg0, s32, 0xFC) & 0x40000) {
            D_80116A20 = 1;
        }
    }
    return (s32) var_a2;
}
