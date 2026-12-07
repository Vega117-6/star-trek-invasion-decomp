/** Mission_FindTriggerNode @ 0x800968AC (GAME.OVL) [confirmed]
 * Node of 8 bytes: +1 = trigger count, +2 u16 = first trigger in 8011c2a0 (step 0x30). Returns the node whose
 * trigger series contains the given pointer, 0 if none. Callers Script_BuildProximityWatches and
 * Script_KillDuplicateThread.
 */
#include "common.h"

typedef struct TriggerEntry {
    u8 pad0;
    u8 count;
    u16 first;
    u8 pad1[4];
} TriggerEntry;

extern u16 D_8011C292;
extern TriggerEntry *D_8011C29C;
extern u8 *D_8011C2A0;

TriggerEntry *Mission_FindTriggerNode(u8 *node) {
    TriggerEntry *entry = D_8011C29C;
    u16 i;
    u16 j;
    u8 *p;

    for (i = 0; i < D_8011C292; i++, entry++) {
        p = D_8011C2A0 + entry->first * 0x30;
        for (j = 0; j < entry->count; j++, p += 0x30) {
            if (p == node) return entry;
        }
    }
    return 0;
}
