#include "common.h"
/** Mission_ResolveHandle @ 0x80096118 (GAME.OVL) [confirmed]
 * Handle = (type<<16)|index: type via Mission_GetHandleType, mapped by Mission_MapHandleType (0->0 object, 1->1
 * group, 0x16->2 composite, other 'oh dear dear' and 0xFFFF), then Mission_GetRecordByType(type,index) returns
 * the record.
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

s32 Mission_GetHandleType();                        /* extern */
M2C_UNK Mission_GetRecordByType(s32, s32);          /* extern */
s32 Mission_MapHandleType(s32);                     /* extern */

void Mission_ResolveHandle(s32 arg0) {
    Mission_GetRecordByType(Mission_MapHandleType(Mission_GetHandleType() & 0xFFFF) & 0xFFFF, arg0 & 0xFFFF);
}
