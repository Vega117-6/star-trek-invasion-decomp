/** Fx_DestroyAttachedSparkJets @ 0x80027AF0 (SLUS_009.24) [confirmed]
 * destructor +0x4C of Fx_CreateAttachedSparkJets: Mem_Free(obj+0x9C) and Obj_Destroy(obj); no direct caller.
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
M2C_UNK Obj_Destroy(void *);                        /* extern */

void Fx_DestroyAttachedSparkJets(void *arg0) {
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x9C));
    Obj_Destroy(arg0);
}
