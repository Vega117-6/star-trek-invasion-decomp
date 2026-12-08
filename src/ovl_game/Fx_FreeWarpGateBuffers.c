#include "common.h"
/** Fx_FreeWarpGateBuffers @ 0x800F9794 (GAME.OVL) [confirmed]
 * Callback +0x4C of Fx_CreateWarpGate. Frees the buffers at the pointers 0x8011E7F8, 0x8011E7FC and 0x8011E800.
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
extern s32 D_8011E7F8;
extern s32 D_8011E7FC;
extern s32 D_8011E800;

void Fx_FreeWarpGateBuffers(void) {
    Mem_Free(D_8011E7F8);
    Mem_Free(D_8011E7FC);
    Mem_Free(D_8011E800);
}
