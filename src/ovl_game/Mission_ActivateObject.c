#include "common.h"
/** Mission_ActivateObject @ 0x800A0D48 (GAME.OVL) [confirmed]
 * Creates the object's ship: class with type +0xa==0xd -> Mission_SpawnPlayerSpecial; node with bit0 (player) ->
 * Mission_SpawnPlayer; otherwise Mission_SpawnShip. Skips classes 0x14/0x15/0x16 if 8011daf6!=0 and 8005bd44==0.
 * For classes 2 and 4 adjusts entity flags +0xfc (clears 4/0x10000/0x8000; class 2 adds 0x80000000).
 */

typedef struct ShipType {
    u8 pad0[0xA];
    s16 kind;
    u8 pad1[0x44 - 0xC];
} ShipType;

typedef struct Spawn {
    u8 pad0[4];
    u8 flags;
    u8 pad1[3];
} Spawn;

typedef struct Body {
    u8 pad0[0x4C];
    s32 field4C;
    s32 field50;
    u8 pad1[0xFC - 0x54];
    u32 flags;
} Body;

typedef struct Obj {
    u16 spawnIndex;
    u8 pad0[0x18];
    u8 typeIndex;
    u8 pad1;
    Body *body;
} Obj;

extern ShipType *D_8011C2FC;
extern Spawn *D_8011C29C;
extern s16 D_8011DAF6;
extern s32 D_8005BD44;

void Mission_SpawnPlayer(Obj *obj);
void Mission_SpawnPlayerTurret(Obj *obj);
void Mission_SpawnShip(Obj *obj);

s32 Mission_ActivateObject(Obj *obj) {
    ShipType *type = &D_8011C2FC[obj->typeIndex];
    Spawn *spawn = 0;
    u32 idx;

    if (D_8011DAF6 == 0 || D_8005BD44 != 0 ||
        ((u32)((u16)type->kind - 0x14) >= 2 && type->kind != 0x16)) {
        idx = obj->spawnIndex;
        if (idx != 0xFFFF) {
            spawn = &D_8011C29C[idx];
        }
        if (type->kind == 0xD) {
            Mission_SpawnPlayerTurret(obj);
        } else if (spawn != 0 && (spawn->flags & 1)) {
            Mission_SpawnPlayer(obj);
        } else {
            Mission_SpawnShip(obj);
        }
        if (type->kind != 4) {
            if (type->kind != 2) {
                return 1;
            }
        }
        {
            if (obj->body->flags & 4) {
                obj->body->flags ^= 4;
            }
            if (obj->body->flags & 0x10000) {
                obj->body->flags ^= 0x10000;
            }
            if (obj->body->flags & 0x8000) {
                obj->body->flags ^= 0x8000;
            }
            if (type->kind == 2) {
                obj->body->flags |= 0x80000000;
            }
            obj->body->field50 = obj->body->field4C;
        }
    }
    return 1;
}
