#include "common.h"
/** Mission_FindPlayerObject @ 0x8009FA34 (GAME.OVL) [confirmed]
 * Scans the objects 0x8011C2DC (count 0x8011C2D6, step 0x24) and returns the first whose node (0x8011C29C +
 * obj[+0]*8) has bit 1 of byte +4, i.e. the player object. Otherwise returns 0. No jal caller (dead code).
 */

typedef struct PlayerObject { u16 typeIndex; u8 unk2[34]; } PlayerObject;
typedef struct TypeEntry { u8 a[4]; u8 flags; u8 b[3]; } TypeEntry;
extern TypeEntry *D_8011C29C;
extern u16 D_8011C2D6;
extern PlayerObject *D_8011C2DC;
PlayerObject *Mission_FindPlayerObject(void) {
    u16 count = D_8011C2D6;
    PlayerObject *obj = D_8011C2DC;
    TypeEntry *types;
    u16 i = 0;
    if (count != 0) {
        types = D_8011C29C;
        do {
            TypeEntry *t = (TypeEntry *)((u8 *)types + obj->typeIndex * 8);
            if (t->flags & 1) {
                return obj;
            }
            i++;
            obj++;
        } while (i < count);
    }
    return 0;
}
