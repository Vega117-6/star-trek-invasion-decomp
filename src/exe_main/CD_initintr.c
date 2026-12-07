/** CD_initintr @ 0x80045B1C (SLUS_009.24) [confirmed]
 * Read: zeroes the CD callbacks (0x8004FBE8/EC/F4/F8), ResetCallback, InterruptCallback(2,...) (IRQ2 = CD-ROM);
 * called by Lib_CdResetMode.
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

M2C_UNK InterruptCallback(M2C_UNK, M2C_UNK *);      /* extern */
M2C_UNK ResetCallback();                            /* extern */
extern s32 D_8004FBE8;
extern s32 D_8004FBEC;
extern s32 D_8004FBF4;
extern s32 D_8004FBF8;
extern M2C_UNK func_800460A8;

void CD_initintr(void) {
    D_8004FBEC = 0;
    D_8004FBE8 = 0;
    D_8004FBF8 = 0;
    D_8004FBF4 = 0;
    ResetCallback();
    InterruptCallback(2, &func_800460A8);
}
