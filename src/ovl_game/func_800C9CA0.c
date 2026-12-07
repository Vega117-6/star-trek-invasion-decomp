/** Versus_IsSpawnPointBlocked @ 0x800C9CA0 (GAME.OVL) [confirmed]
 * Read: scans the ship list 1 and returns 1 if another ship with flag 4 is within radius(+0xF8)*9/8.
 */
#include "common.h"

typedef struct Entity {
    u8 pad00[0xC];
    s8 active;          /* 0x0C */
    u8 pad0D[0x14 - 0xD];
    s32 posX;           /* 0x14 */
    s32 posY;           /* 0x18 */
    s32 posZ;           /* 0x1C */
    u8 pad20[0xF8 - 0x20];
    s32 radius;         /* 0xF8 */
    s32 flags;          /* 0xFC */
    u8 pad100[0x130 - 0x100];
    struct Entity *next; /* 0x130 */
} Entity;

extern void *Obj_GetListHead(s32);
extern s32 Math_ApproxDistance3(s32, s32, s32, s32);

s32 Versus_IsSpawnPointBlocked(Entity *arg0) {
    Entity *ent;

    ent = Obj_GetListHead(1);
    if (ent != NULL) {
        do {
            if (ent->active != 0) {
                if (ent != arg0) {
                    if (ent->flags & 4) {
                        if (Math_ApproxDistance3(arg0->posX - ent->posX, arg0->posY - ent->posY,
                                                 arg0->posZ - ent->posZ, arg0->posX)
                            < ent->radius + (ent->radius >> 3)) {
                            return 1;
                        }
                    }
                }
            }
            ent = ent->next;
        } while (ent != NULL);
    }
    return 0;
}
