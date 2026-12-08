#include "common.h"
/** Weapon_ComputeGroupMaskFlags @ 0x8007BB90 (GAME.OVL) [confirmed]
 * Read: index k=0/1/2 depending on whether *param_2 == param_2[4] (k=2), param_2[8] (k=1) or other (k=0); mode 0
 * clears the three flags 8011AC18/1C/20, 1 only k, 2 all except k, 3 all; Weapon_SetupLoadout calls it with mode
 * 1.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern s32 D_8011AC18[];
extern s32 D_8011AC1C;
extern s32 D_8011AC20;

void Weapon_ComputeGroupMaskFlags(s32 arg0, void *arg1) {
    s32 temp_v1;
    s32 var_a2;
    s32 *flags;
    s32 *slot;

    temp_v1 = FIELD(arg1, s32, 0);
    var_a2 = 2;
    if (temp_v1 != FIELD(arg1, s32, 0x10)) {
        var_a2 = temp_v1 == FIELD(arg1, s32, 0x20);
    }
    switch (arg0) {
    case 0:
        D_8011AC20 = 0;
        D_8011AC1C = 0;
        D_8011AC18[0] = 0;
        return;
    case 1:
        flags = D_8011AC18;
        slot = flags + var_a2;
        D_8011AC20 = 0;
        D_8011AC1C = 0;
        flags[0] = 0;
        *slot = 1;
        return;
    case 2:
        flags = D_8011AC18;
        slot = flags + var_a2;
        D_8011AC20 = 1;
        D_8011AC1C = 1;
        flags[0] = 1;
        *slot = 0;
        return;
    case 3:
        D_8011AC20 = 1;
        D_8011AC1C = 1;
        D_8011AC18[0] = 1;
        return;
    }
}
