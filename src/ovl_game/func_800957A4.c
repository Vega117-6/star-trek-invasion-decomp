/** Mission_GetObjectGroup @ 0x800957A4 (GAME.OVL) [confirmed]
 * Called by Script_DispatchEvent: group = 8011c2e4 + byte(+0x1b of the object)*0x14, 0 if the byte is 0xFF. The
 * byte +0x1b is written 0xFF by Mission_SpawnObjectByTypeName and read by Mission_BuildGroupMemberLists.
 */
#include "common.h"

typedef struct { u8 pad[0x14]; } Group;
typedef struct { u8 pad[0x1B]; u8 group; } Obj;
extern Group *D_8011C2E4;
Group *Mission_GetObjectGroup(Obj *obj) {
    if (obj->group != 0xFF) {
        return &D_8011C2E4[obj->group];
    }
    return NULL;
}
