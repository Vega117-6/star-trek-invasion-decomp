#include "common.h"
/** Path_GetNodeIndex @ 0x80093918 (GAME.OVL) [confirmed]
 * Returns (param_1 - 0x8011c250)/0x44, the index of the node in the path table.
 */

extern u8 *D_8011C250;
u16 Path_GetNodeIndex(u8 *node) {
    return (u32)(node - D_8011C250) / 68;
}
