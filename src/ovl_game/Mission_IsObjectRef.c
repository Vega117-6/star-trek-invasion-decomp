#include "common.h"
/** Mission_IsObjectRef @ 0x800B5608 (GAME.OVL) [confirmed]
 * True if the pointer lies in [0x8011c310, 0x8011c310 + count(0x8011c30c)*0x24 - 0x24] (mission object table,
 * alignment not checked); used to tell object/set/group apart in references.
 */

typedef struct { s32 pad[9]; } MissionObject;
extern u16 D_8011C30C;
extern MissionObject *D_8011C310;
s32 Mission_IsObjectRef(MissionObject *p) {
    s32 n = D_8011C30C;
    MissionObject *first = D_8011C310;
    MissionObject *last = &first[n - 1];
    s32 r = 0;
    if (p >= first) {
        r = p <= last;
    }
    return r;
}
