/** Obj_GetSizeClass @ 0x800FC7C0 (GAME.OVL) [confirmed]
 * Returns 0/1/2 from the scale byte +0xD of the object (<0, 0..1, >1); used as shift in the thrusts of 800FC7EC
 * and 800FD780.
 */
#include "common.h"

typedef struct { u8 pad[0xD]; s8 size; } Obj;
s32 Obj_GetSizeClass(Obj *obj) {
    if (obj->size < 0) {
        return 0;
    }
    if (obj->size < 2) {
        return 1;
    }
    return 2;
}
