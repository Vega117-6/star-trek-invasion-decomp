/** Mission_FreeRuntime @ 0x800977AC (GAME.OVL) [confirmed]
 * Game_Main shutdown (line 386): Mem_Free of 80058cb0 and 80058cb4 if non-null (allocated by the paths, Path_*)
 * and of 80115f94 (group member lists from Mission_BuildGroupMemberLists), clearing only the last one.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_80058CB0;
extern s32 D_80058CB4;
extern s32 D_80115F94;

void Mission_FreeRuntime(void) {
    if (D_80058CB0 != 0) {
        Mem_Free(D_80058CB0);
    }
    if (D_80058CB4 != 0) {
        Mem_Free(D_80058CB4);
    }
    if (D_80115F94 != 0) {
        Mem_Free(D_80115F94);
        D_80115F94 = 0;
    }
}
