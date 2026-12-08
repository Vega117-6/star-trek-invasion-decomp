#include "common.h"
/** AiGroup_FreeGuide @ 0x800FFF90 (GAME.OVL) [confirmed]
 * Obj_Destroy of the entity at +0x1C of the record (if it exists) and Mem_Free of the record; only caller
 * AiGroup_Destroy, which applies it to the group's guide +0x54 (the NAV POINT created by Boss_LaunchParasites).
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

M2C_UNK Mem_Free(void *);                           /* extern */
M2C_UNK Obj_Destroy(s32);                           /* extern */

void AiGroup_FreeGuide(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_a0 != 0) {
        Obj_Destroy(temp_a0);
    }
    Mem_Free(arg0);
}
