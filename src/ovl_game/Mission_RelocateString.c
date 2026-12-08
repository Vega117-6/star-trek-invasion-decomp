#include "common.h"
/** Mission_RelocateString @ 0x80097088 (GAME.OVL) [confirmed]
 * *(u32*)p = 8011c268 + u16(*p): converts the 16-bit offset into a pointer in the mission file's string table.
 * Only caller Mission_FixupPointers (one call per string field).
 */

extern s32 D_8011C268;
void Mission_RelocateString(s32 *p) {
    *p = D_8011C268 + *(u16 *)p;
}
