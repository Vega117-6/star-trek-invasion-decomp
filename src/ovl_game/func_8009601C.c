#include "common.h"
/** Mission_IsSecondaryScriptEntry @ 0x8009601C (GAME.OVL) [confirmed]
 * Returns 1 if the address is outside table 8011c2f4 (count 8011c2f0, step 0x1c), i.e. it belongs to the section
 * 12 function table (8011c2ec); used by Mission_ResolveScriptEntry to choose the bytecode base.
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

extern u16 D_8011C2F0;
extern u32 D_8011C2F4;

s32 Mission_IsSecondaryScriptEntry(u32 arg0) {
    s32 var_a2;

    var_a2 = 0;
    if ((arg0 < (u32) D_8011C2F4) || (arg0 >= (u32) (D_8011C2F4 + (D_8011C2F0 * 0x1C)))) {
        var_a2 = 1;
    }
    return var_a2;
}
