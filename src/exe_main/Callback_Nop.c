/** Callback_Nop @ 0x80030514 (SLUS_009.24) [confirmed]
 * No decompile (empty body); Obj_Create/Obj_Destroy set it as default draw +0x40 and update +0x48/+0x50.
 * Obj_Destroy uses it to switch off drawing.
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

void Callback_Nop(void) {

}
