/** Mission_ResolveScriptEntries @ 0x80095EC8 (GAME.OVL) [confirmed]
 * Called by Mission_ResolveReferences: walks the script function entries (step 0x1c) of 8011c2f4 (section 9,
 * count 8011c2f0) -> 80116138 and of 8011c2ec (section 12, count 8011c2e8) -> 8011613c, filling {ptr, argc}
 * pairs of 8 bytes with Mission_ResolveScriptEntry.
 */
#include "common.h"

typedef struct { u8 pad[0x1C]; } Entry1C;
typedef struct { u8 pad[8]; } Entry8;

void Mission_ResolveScriptEntry(Entry1C *, Entry8 *, s32);
extern Entry8 *D_80116138;
extern Entry8 *D_8011613C;
extern u16 D_8011C2E8;
extern Entry1C *D_8011C2EC;
extern u16 D_8011C2F0;
extern Entry1C *D_8011C2F4;

void Mission_ResolveScriptEntries(void) {
    u16 i;
    Entry8 *slot;
    Entry1C *entry;

    i = 0;
    slot = D_80116138;
    entry = D_8011C2F4;
    while (i < D_8011C2F0) {
        Mission_ResolveScriptEntry(entry, slot, 0);
        i++;
        slot++;
        entry++;
    }
    i = 0;
    slot = D_8011613C;
    entry = D_8011C2EC;
    while (i < D_8011C2E8) {
        Mission_ResolveScriptEntry(entry, slot, 0);
        i++;
        slot++;
        entry++;
    }
}
