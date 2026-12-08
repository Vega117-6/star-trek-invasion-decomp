#include "common.h"
/** Mission_IsSetRef @ 0x800B564C (GAME.OVL) [confirmed]
 * True if the pointer lies in [0x8011c288, 0x8011c288 + count(0x8011c284)*0xc - 0xc] (12-byte set table); a
 * reference that is neither object nor set is a group.
 */

typedef struct { s32 pad[3]; } MissionSet;
extern u16 D_8011C284;
extern MissionSet *D_8011C288;
s32 Mission_IsSetRef(MissionSet *p) {
    s32 n = D_8011C284;
    MissionSet *first = D_8011C288;
    MissionSet *last = &first[n - 1];
    s32 r = 0;
    if (p >= first) {
        r = p <= last;
    }
    return r;
}
