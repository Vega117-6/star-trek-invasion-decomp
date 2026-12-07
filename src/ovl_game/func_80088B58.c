/** Ship_FreeBreakApartController @ 0x80088B58 (GAME.OVL) [confirmed]
 * Read: Mem_Free of (+0x6c)+0x20 and +0x6c, Obj_Destroy; installed in +0x4C by Ship_BreakApart.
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

M2C_UNK Mem_Free(void *);                           /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */

void Ship_FreeBreakApartController(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x6C);
    Mem_Free(M2C_FIELD(temp_s0, void **, 0x20));
    Mem_Free(temp_s0);
    Obj_Destroy(arg0);
}
