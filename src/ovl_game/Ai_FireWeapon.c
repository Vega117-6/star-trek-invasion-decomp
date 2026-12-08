#include "common.h"
/** Ai_FireWeapon @ 0x800BF520 (GAME.OVL) [confirmed]
 * With param_3 == 0 uses the secondary list (param_2+8, Weapon_FindHandlerB), otherwise the primary (param_2+4,
 * Weapon_FindHandlerA; falls back to Ai_FireRandomWeapon); weapons 0x11/0x14 are replaced by
 * Ai_GetAdjacentWeapon if obj+0x104&0x10, or almost always for non-capital ships; calls the fire handler (+0).
 */

typedef struct Slot { void (*fn)(void *, struct Slot *); } Slot;
typedef struct WeaponSet {
    u16 primaryCount;
    u16 secondaryCount;
    s32 *primaryList;
    s32 *secondaryList;
} WeaponSet;
typedef struct WeaponDef { u8 pad[52]; } WeaponDef;

extern s32 g_RandomSeed;
extern WeaponDef *D_8011C308;
extern Slot *Weapon_FindAiPrimarySlot(s32);
extern Slot *Weapon_FindAiSecondarySlot(s32);
extern void Ai_FireRandomWeapon(void *, void *);
extern s32 Ai_GetAdjacentWeapon(void *, s32, void *);

void Ai_FireWeapon(u8 *ship, WeaponSet *set, s32 usePrimary, s32 idx, u8 force) {
    Slot *slot;
    s32 weapon;
    s32 type;

    if (idx < 0) {
        idx = type = 0;
    }
    if ((u8)usePrimary) {
        if (idx != 0 && idx >= set->primaryCount) {
            idx = set->primaryCount - 1;
        }
        slot = Weapon_FindAiPrimarySlot(set->primaryList[idx]);
        if (slot == 0) {
            Ai_FireRandomWeapon(ship, set);
            return;
        }
    } else {
        if (idx != 0 && idx >= set->secondaryCount) {
            idx = set->secondaryCount - 1;
        }
        weapon = set->secondaryList[idx];
        type = (WeaponDef *)weapon - D_8011C308;
        if (type == 0x11) goto check;
        if (type == 0x14) {
check:
            if (!(*(u32 *)(ship + 0x104) & 0x10)) {
                if (*(u32 *)(ship + 0xFC) & 0x100000) goto rnd;
                if (force) {
rnd:
                    g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                    if ((g_RandomSeed & 7) == 0) {
                        goto keep;
                    }
                }
            }
            weapon = Ai_GetAdjacentWeapon(ship, weapon, set);
        }
keep:
        if (weapon == 0) {
            return;
        }
        slot = Weapon_FindAiSecondarySlot(weapon);
        if (slot == 0) {
            return;
        }
    }
    slot->fn(ship, slot);
}
