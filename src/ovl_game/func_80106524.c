#include "common.h"
/** Borg_OnSphereDestroyed @ 0x80106524 (GAME.OVL) [confirmed]
 * Callback +0x50 of the spheres (installed by SpawnSphere): decrements the counter 801206C8 and calls the
 * destructor +0x4C.
 */

typedef struct Obj { u8 pad[0x4C]; void (*fn)(struct Obj *); } Obj;
extern u16 D_801206C8[];
void Borg_OnSphereDestroyed(Obj *o) {
    u16 *p = D_801206C8;
    *p = *p - 1;
    o->fn(o);
}
