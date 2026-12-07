/** Obj_ResetSpinSubMeshes @ 0x800DDD80 (GAME.OVL) [confirmed]
 * Zeroes angle +0x54 and speed +0x58, calls Obj_SpinSubMeshes and sets word 80118874 to 0; only caller
 * NamedObj_SetupThoop.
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

M2C_UNK Obj_SpinSubMeshes();                        /* extern */
extern s32 D_80118874;

void Obj_ResetSpinSubMeshes(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    Obj_SpinSubMeshes();
    D_80118874 = 0;
}
