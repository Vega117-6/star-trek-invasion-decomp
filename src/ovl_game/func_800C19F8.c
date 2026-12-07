/** Ai_ExecuteAction @ 0x800C19F8 (GAME.OVL) [confirmed]
 * Looks up the handler of weapon param_2 first in Weapon_FindHandlerA, then Weapon_FindHandlerB, and calls its
 * fire function on the ship. Callers Ai_UpdateScriptedFireObject (mode -1) and Ai_UpdateCloakAttack.
 */
#include "common.h"

typedef struct Slot { void (*fn)(void *, struct Slot *); } Slot;
extern Slot *Weapon_FindAiPrimarySlot(void *);
extern Slot *Weapon_FindAiSecondarySlot(void *);

void Ai_ExecuteAction(void *ship, void *weapon) {
    Slot *slot;

    slot = Weapon_FindAiPrimarySlot(weapon);
    if (slot == 0) {
        slot = Weapon_FindAiSecondarySlot(weapon);
        if (slot == 0) {
            return;
        }
    }
    slot->fn(ship, slot);
}
