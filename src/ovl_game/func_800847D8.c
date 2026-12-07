/** Mission_FindShipTypeByName @ 0x800847D8 (GAME.OVL) [confirmed]
 * Compares the name with strcmp against each entry of the ship type table 8011c2fc (stride 0x44, count 8011c2f8)
 * and returns the found entry
 */
#include "common.h"

s32 strcmp(s32, s32);
extern u16 D_8011C2F8;
extern void *D_8011C2FC;

void *Mission_FindShipTypeByName(s32 arg0) {
    s32 index;
    u8 *entry;

    entry = D_8011C2FC;
    index = 0;
    if (D_8011C2F8 != 0) {
        do {
            if (strcmp(*(s32 *)(entry + 4), arg0) == 0) {
                return entry;
            }
            index += 1;
            entry += 0x44;
        } while ((u16) index < D_8011C2F8);
    }
    return 0;
}
