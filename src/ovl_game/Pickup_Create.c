#include "common.h"
/** Pickup_Create @ 0x800F6AF0 (GAME.OVL) [confirmed]
 * Creates the object with x03064c using the pickup entry model (+0x10) and sets callback 0x800F6B64, which shows
 * the texts 'PICKUP:  SPEED'..'PICKUP:  INVINCIBILITY' (string table 0x8004F6E8, indices 78-89).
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

void *Obj_Create(s16, s32, s32, s32, s32);          /* extern */
extern M2C_UNK Pickup_UpdateObject;

void Pickup_Create(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = Obj_Create(M2C_FIELD(arg1, s16 *, 0x10), M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Pickup_UpdateObject;
    M2C_FIELD(temp_v0, s8 *, 0x166) = 0;
    M2C_FIELD(temp_v0, s8 *, 0xD) = 1;
    M2C_FIELD(temp_v0, s32 *, 0xB8) = (s32) M2C_FIELD(arg1, s16 *, 4);
    M2C_FIELD(temp_v0, s32 *, 0x54) = (s32) M2C_FIELD(arg1, s16 *, 6);
}
