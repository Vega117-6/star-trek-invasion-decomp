/** Ai_GetAdjacentWeapon @ 0x800BF8CC (GAME.OVL) [confirmed]
 * Given the index in the weapon list returns the next entry (index < 1) or the previous one; zero if beyond the
 * end. Used only by Ai_FireWeapon (weapons 0x11 and 0x14). The index parameter arrives in $a3, which Ghidra does
 * not show in the caller.
 */
#include "common.h"

typedef struct WeaponList {
    s16 unk0;
    u16 count;
    s32 unk4;
    s32 *items;
} WeaponList;

s32 Ai_GetAdjacentWeapon(s32 unk0, s32 unk1, WeaponList *list, s32 index) {
    if (index > 0) {
        return list->items[index - 1];
    }
    if (index < list->count - 1) {
        return list->items[index + 1];
    }
    return 0;
}
