/** Obj_UpdateAllAnims @ 0x8001ADD0 (SLUS_009.24) [confirmed]
 * body of 3 calls in sequence: Obj_UpdateModelAnims, Obj_UpdateTextureAnims, Obj_UpdateLightPointAnims; no
 * direct caller in the decompile (function pointer).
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

M2C_UNK Obj_UpdateLightPointAnims(s32);             /* extern */
M2C_UNK Obj_UpdateModelAnims();                     /* extern */
M2C_UNK Obj_UpdateTextureAnims(s32);                /* extern */

void Obj_UpdateAllAnims(s32 arg0) {
    Obj_UpdateModelAnims();
    Obj_UpdateTextureAnims(arg0);
    Obj_UpdateLightPointAnims(arg0);
}
