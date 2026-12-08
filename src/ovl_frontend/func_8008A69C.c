#include "common.h"
/** MissionSelect_Free @ 0x8008A69C (FRONTEND.OVL) [confirmed]
 * Mem_Free of the four models loaded by MissionSelect_Init; called from Frontend_Shutdown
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_800AF530;
extern s32 D_800AF548;
extern s32 D_800AF550;
extern s32 D_800AF558;

void MissionSelect_Free(void) {
    Mem_Free(D_800AF530);
    Mem_Free(D_800AF548);
    Mem_Free(D_800AF550);
    Mem_Free(D_800AF558);
}
