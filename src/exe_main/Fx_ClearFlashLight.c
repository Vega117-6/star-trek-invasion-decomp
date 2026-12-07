/** Fx_ClearFlashLight @ 0x80026B4C (SLUS_009.24) [confirmed]
 * only writes 0x8005B6F8=0 (active flag of the flash light read by Obj_RenderAll); the Ghidra comment
 * _SsVmDamperOff is a false positive; called from Game_Main.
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

extern s16 D_8005B6F8;

void Fx_ClearFlashLight(void) {
    D_8005B6F8 = 0;
}
