#include "common.h"
/** Mission_IsObjectInGroup @ 0x8009EE28 (GAME.OVL) [confirmed]
 * True if obj!=0 and Mission_GetObjectGroup (800957a4: 8011c2e4+obj[+0x1b]*0x14, 0 if 0xff) matches the given
 * group record; called by Script_Op_InGroup 8009d9fc, Script_Op_NotInGroup 8009da54 and Mission_IsInComposite
 * 800957d8.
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

s32 Mission_GetObjectGroup();                       /* extern */

s32 Mission_IsObjectInGroup(s32 arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != 0) {
        var_v0 = Mission_GetObjectGroup() == arg1;
    }
    return var_v0;
}
