/** Script_SetShipAvoidanceEnabled @ 0x800A298C (GAME.OVL) [confirmed]
 * Callback for cmd 47: arg0 != 0 clears bit 0x20 of Obj+0x100 (avoidance active), arg0 == 0 sets it;
 * Ai_UpdateCollisionAvoidance (0x800835bc) skips ships with that bit. The old name did not say what the argument
 * meant.
 */
#include "common.h"

typedef struct { u8 pad[0x100]; s32 flags; } Ship;
typedef struct { u8 pad[0x1C]; Ship *ship; } Obj;
s32 Script_SetShipAvoidanceEnabled(Obj *obj, s32 *args) {
    Ship *s;
    s = obj->ship;
    if (s != NULL) {
        if (args[0] != 0) {
            s->flags &= ~0x20;
        } else {
            s->flags |= 0x20;
        }
    }
    return 1;
}
