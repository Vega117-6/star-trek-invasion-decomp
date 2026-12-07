/** Mission_PostShipEvent @ 0x800AD7E0 (GAME.OVL) [confirmed]
 * (record, event, arg0, number of args, group flag): Script_RaiseEvent(*record,0xff,event,&arg0,n) and, if
 * group!=0, Script_DispatchEvent. Wide use: 23 callers (keys 0x34-0x3B, 0x13-0x18, 0x17, 0x30, etc.), not only
 * the ids listed in the previous note.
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

M2C_UNK Script_DispatchEvent(s32 *, s32, s32, M2C_UNK *, s32); /* extern */
M2C_UNK Script_RaiseEvent(s32, M2C_UNK, s32, M2C_UNK *, s32); /* extern */

void Mission_PostShipEvent(s32 *arg0, s32 arg1, M2C_UNK arg2, s32 arg3, u8 arg4) {
    s32 temp_s2;

    temp_s2 = arg1 & 0xFF;
    Script_RaiseEvent(*arg0, 0xFF, temp_s2, &arg2, arg3 & 0xFFFF);
    if (arg4 != 0) {
        Script_DispatchEvent(arg0, temp_s2, arg3 & 0xFF, &arg2, 0xFF);
    }
}
