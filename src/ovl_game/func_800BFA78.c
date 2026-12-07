/** Weapon_FindAiPrimarySlot @ 0x800BFA78 (GAME.OVL) [confirmed]
 * Searches the primaries of loadout 2 (8011A5E0+2*0x1E0=8011A9A0, step 0x20, count DAT_8005C1B0) for the entry
 * with +8 == (param_1-8011C308)/0x34 and returns its address; callers Ai_FireWeapon, Ai_FireRandomWeapon,
 * Ai_ExecuteAction.
 */
#include "common.h"

typedef struct WeaponSlot {
    s32 field00;
    s32 field04;
    s32 key;        /* 0x08 */
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
} WeaponSlot;

extern s32 D_8011C308;
extern WeaponSlot D_8011A9A0[];
extern s16 D_8005C1B0;

void *Weapon_FindAiPrimarySlot(s32 arg0) {
    s32 key;
    u16 i;

    key = ((arg0 - D_8011C308) * (s32)0xC4EC4EC5) >> 2;
    for (i = 0; i < D_8005C1B0; i++) {
        if (D_8011A9A0[i].key == key) {
            return &D_8011A9A0[i];
        }
    }
    return NULL;
}
