/** Script_Cmd_SetEnergyBarrierActive @ 0x800A2140 (GAME.OVL) [confirmed]
 * Command 87 (2 args): EnergyBarrier_SetActive(entity arg0, arg1!=0): for each barrier with one end on that
 * entity writes +0x56 and, if it changes, Fx_AddScreenFlash(200). 3 uses in MISS5, always arg1=1.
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

M2C_UNK EnergyBarrier_SetActive(s32, s32);          /* extern */

s32 Script_Cmd_SetEnergyBarrierActive(s32 arg0, void *arg1) {
    EnergyBarrier_SetActive(M2C_FIELD(M2C_FIELD(arg1, void **, 0), s32 *, 0x1C), M2C_FIELD(arg1, s32 *, 4));
    return 1;
}
