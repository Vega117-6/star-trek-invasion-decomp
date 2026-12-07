/** Ship_RestoreSuspendedFlags @ 0x800AC42C (GAME.OVL) [confirmed]
 * Restores bits 0x10000, 0x8000 and 0x8000000 to obj+0xFC from the three fields +8,+4,+0xC of the block saved by
 * Ai_OrderSuspendShip in ext+0x168 (which had cleared them); another caller Fx_StartShipSquash.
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

void Ship_RestoreSuspendedFlags(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 8) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) | 0x10000);
    }
    if (M2C_FIELD(arg1, s32 *, 4) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) | 0x8000);
    }
    if (M2C_FIELD(arg1, s32 *, 0xC) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) | 0x08000000);
    }
}
