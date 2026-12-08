#include "common.h"
/** Ship_StartComponentDestruction @ 0x80110BBC (GAME.OVL) [confirmed]
 * Called by Ship_DestroyComponent: Obj_Create with timer +0x60=0x3c (60 frames), ship +0x54, shape record +0x58,
 * part +0x5C and callback +0x48 Ship_UpdateComponentDestruction.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Ship_UpdateComponentDestruction;

void Ship_StartComponentDestruction(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, 0, 0, 0, 1);
    M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3C;
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x58) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x5C) = arg2;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ship_UpdateComponentDestruction;
}
