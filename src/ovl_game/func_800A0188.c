/** Script_CheckEventParam @ 0x800A0188 (GAME.OVL) [confirmed]
 * Args (param descriptor, trigger condition, event value, trigger): resolves the condition with
 * Mission_ResolveHandleIfValid (not if desc bit 0x80 = literal value); for codes 5/6 with bit 0x80 means
 * event_value <= threshold (distance), otherwise equality. Only caller 8009f43c.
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

u32 Mission_ResolveHandleIfValid(s32, s32);         /* extern */

s32 Script_CheckEventParam(s32 *arg0, s32 *arg1, u32 arg2, u8 *arg3) {
    u32 temp_a0;

    temp_a0 = Mission_ResolveHandleIfValid(*arg0, *arg1);
    if (((u32) (*arg3 - 5) < 2U) && (*arg0 & 0x80)) {
        return temp_a0 >= arg2;
    }
    return arg2 == temp_a0;
}
