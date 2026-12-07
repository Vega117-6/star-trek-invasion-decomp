/** MemCard_Stop @ 0x80089138 (FRONTEND.OVL) [confirmed]
 * MemCardStop, MemCardSync and 0x80037980 (pad restore)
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

M2C_UNK MemCardStop();                              /* extern */
M2C_UNK MemCardSync(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK Pad_InitActuators();                        /* extern */
extern M2C_UNK D_800ABF18;
extern M2C_UNK D_800ABF34;

void MemCard_Stop(void) {
    MemCardStop();
    MemCardSync(0, &D_800ABF18, &D_800ABF34);
    Pad_InitActuators();
}
