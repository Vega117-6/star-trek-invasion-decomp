#include "common.h"
/** Path_FindAttackPathById @ 0x80096A64 (GAME.OVL) [confirmed]
 * Searches section 15 for the record whose byte +0x42 equals the id (in files 0 and 1, two records per file);
 * only caller Ai_UpdateAttack 80082118 (dodge, looks for id 1); consistent with Path_IsAttackPathRecord.
 */

extern u16 D_8011C26E;
extern u8 *D_8011C278;

void *Path_FindAttackPathById(s32 arg0) {
    u8 *entry;
    u16 index;
    u16 count;
    u8 id;

    count = D_8011C26E;
    entry = D_8011C278;
    id = arg0;
    index = 0;
    while (index < count) {
        if (entry[0x42] == id) {
            return entry;
        }
        index++;
        entry += 0x44;
    }
    return 0;
}
