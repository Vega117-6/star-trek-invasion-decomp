#include "common.h"
/** MemCardMenu_GetReturnScreen @ 0x80086D1C (FRONTEND.OVL) [confirmed]
 * Read: returns 0x800ABF1E (return screen set before entering the memory card menu, fe.md); called from
 * Screen_MemCard_Handler and Screen_HiScoreSave_Handler.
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

extern s16 D_800ABF1E;

s16 MemCardMenu_GetReturnScreen(void) {
    return D_800ABF1E;
}
