#include "common.h"
/** MemCardInit @ 0x800916B8 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: InitCARD/StartCARD/_bu_init (Lib_McrdInitCard)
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

M2C_UNK Lib_McrdInitCard();                         /* extern */
extern s32 D_800AFBC4;
extern s32 D_800AFC08;

void MemCardInit(void) {
    D_800AFBC4 = 0;
    D_800AFC08 = 0;
    Lib_McrdInitCard();
}
