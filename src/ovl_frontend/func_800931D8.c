#include "common.h"
/** Lib_McrdInitCard @ 0x800931D8 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: InitCARD (0x80043920), StartCARD (0x8004398C), _bu_init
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

M2C_UNK InitCARD();                                 /* extern */
M2C_UNK StartCARD();                                /* extern */
M2C_UNK _bu_init();                                 /* extern */

void Lib_McrdInitCard(void) {
    InitCARD();
    StartCARD();
    _bu_init();
}
