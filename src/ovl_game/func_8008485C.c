/** Mission_FindObjectByShipTypeName @ 0x8008485C (GAME.OVL) [confirmed]
 * Returns the OBJECT record (table 8011c310, stride 0x24) whose byte +0x1a indicates the ship type found by name
 * (a0) with Mission_FindShipTypeByName, or 0; does not return a model. Sole caller BorgTube_SpawnNodeShip
 * 80104ed4.
 */
#include "common.h"

s32 Mission_FindShipTypeByName();
extern u16 D_8011C30C;
extern void *D_8011C310;
extern s32 D_8011C2FC;

void *Mission_FindObjectByShipTypeName(void) {
    s32 shipType;
    u16 count;
    u16 index;
    u8 *entry;
    u8 typeIndex;

    shipType = Mission_FindShipTypeByName();
    count = D_8011C30C;
    index = 0;
    entry = D_8011C310;
    if (count != 0) {
        do {
            typeIndex = entry[0x1A];
            if (typeIndex != 0xFF) {
                if (D_8011C2FC + typeIndex * 0x44 == shipType) {
                    index += 1;
                    return entry;
                }
            }
            index += 1;
            entry += 0x24;
        } while (index < count);
    }
    return 0;
}
