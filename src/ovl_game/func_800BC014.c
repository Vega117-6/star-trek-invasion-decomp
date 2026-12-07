/** Ship_StartTemporaryVanish @ 0x800BC014 (GAME.OVL) [confirmed]
 * Called by Ship_ApplyDamage when the class table +10 is 0x14 (damage zeroed): if +0xfc&0x400000==0 creates a
 * timer with +0xb8=0x168, callback +0x48 Ship_UpdateDelayedAppear and calls Ship_StartVanish.
 */
#include "common.h"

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
M2C_UNK Ship_StartVanish(void *);                   /* extern */
extern M2C_UNK Ship_UpdateDelayedAppear;

void Ship_StartTemporaryVanish(void *arg0) {
    void *temp_v0;

    if (!(M2C_FIELD(arg0, s32 *, 0xFC) & 0x400000)) {
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ship_UpdateDelayedAppear;
        M2C_FIELD(temp_v0, s32 *, 0xB8) = 0x168;
        M2C_FIELD(temp_v0, void **, 0xD0) = arg0;
        Ship_StartVanish(arg0);
    }
}
