/** Weapon_FindAiSecondarySlot @ 0x800BFAF4 (GAME.OVL) [confirmed]
 * Searches the secondaries of loadout 2 (8011AC28+2*0x294=8011B150, step 0x2C, count DAT_8005C1B4) for the entry
 * with +8 == (param_1-8011C308)/0x34; callers Ai_FireWeapon, Ai_FireWeaponWithSpread, Ai_ExecuteAction,
 * Ai_RunRandomActionByMask.
 */
#include "common.h"

typedef struct WeaponSlot2 {
    s32 field00;
    s32 field04;
    s32 key;        /* 0x08 */
    s32 pad[8];
} WeaponSlot2;

extern s32 D_8011C308;
extern WeaponSlot2 D_8011B150[];
extern s16 D_8005C1B4;

void *Weapon_FindAiSecondarySlot(s32 arg0) {
    s32 key;
    u16 i;

    key = ((arg0 - D_8011C308) * (s32)0xC4EC4EC5) >> 2;
    for (i = 0; i < D_8005C1B4; i++) {
        if (D_8011B150[i].key == key) {
            return &D_8011B150[i];
        }
    }
    return NULL;
}
