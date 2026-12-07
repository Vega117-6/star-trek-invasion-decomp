/** Script_Cmd_SetShipField84 @ 0x800A3A04 (GAME.OVL) [hot]
 * Cmd 79: writes the uniform scale of the backdrop model to Obj+0x84 and the extra halo multiplier to Obj+0x88.
 * Both are 0x100 at initialisation. Backdrop_Draw applies the first and passes the product >>8 to
 * Backdrop_DrawHalo. In MISS1 a VM test traced 192 for the model and 96 for the halo with arguments 192 and 128.
 */
#include "common.h"

typedef struct { u8 pad[0x84]; s32 unk84; s32 unk88; } ShipState;
typedef struct { u8 pad[0x1C]; ShipState *state; } PlacedObject;
s32 Ai_IsPlacedObjectAlive(PlacedObject *o);
s32 Script_Cmd_SetShipField84(void *ctx, s32 *args) {
    PlacedObject *o;
    ShipState *st;
    s32 a;
    s32 b;
    o = (PlacedObject *)*args;
    args++;
    a = args[0];
    b = args[1];
    if (Ai_IsPlacedObjectAlive(o)) {
        st = o->state;
        st->unk84 = a;
        st->unk88 = b;
    }
    return 1;
}
