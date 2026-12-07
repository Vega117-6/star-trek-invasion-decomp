/** Mission_SpawnObjectByTypeName @ 0x800848EC (GAME.OVL) [confirmed]
 * a0=type name. Allocates an object record of 0x24 (memset 0, node +0=0xFFFF, +0x1a=type index, +0x1b=0xFF no
 * group), activates it with Mission_ActivateObject, sets flag +0x20|=8 (hostile) and RETURNS the record ($v0).
 * Callers: Boss_LaunchParasites('NAV POINT'), Mission_SpawnObjectAt.
 */
#include "common.h"

typedef struct ShipType { u8 pad[0x44]; } ShipType;
typedef struct MObj {
    s32 id;
    u8 pad4[0x10];
    s16 x, y, z;
    u8 type;
    u8 team;
    s32 parent;
    u8 flags;
    u8 pad21[3];
} MObj;

extern ShipType *g_ShipTypes;
void *Mem_Alloc(s32);
void Mission_ActivateObject(MObj *);
ShipType *Mission_FindShipTypeByName(char *);
void memset_80042F00(void *, s32, s32);

MObj *Mission_SpawnObjectByTypeName(char *name) {
    ShipType *type;
    MObj *o;

    type = Mission_FindShipTypeByName(name);
    o = Mem_Alloc(sizeof(MObj));
    memset_80042F00(o, 0, sizeof(MObj));
    o->id = -1;
    o->x = 0;
    o->y = 0;
    o->z = 0;
    o->type = type - g_ShipTypes;
    o->team = 0xFF;
    if (o->parent == 0) {
        Mission_ActivateObject(o);
    }
    o->flags |= 8;
    return o;
}
