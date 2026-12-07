/** StSetStream @ 0x80047550 (SLUS_009.24) [confirmed]
 * 5 parameters (mode,start,end,func1,func2): saves the callbacks and zeroes the stream counters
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

M2C_UNK StSetMask(M2C_UNK);                         /* extern */
extern s32 D_80069AE0;
extern s16 D_80069AE4;
extern s32 D_80069AE8;
extern s32 D_80069AF0;
extern s32 D_80069AF8;
extern s32 D_80069B10;
extern s32 D_8006BF70;
extern s32 D_8006BF74;

void StSetStream(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    StSetMask(1);
    D_80069B10 = 0;
    D_8006BF70 = arg3;
    D_80069AE8 = arg0 & 1;
    D_80069AF8 = 0;
    D_80069AF0 = 0;
    D_80069AE4 = 0;
    D_80069AE0 = 0;
    D_8006BF74 = arg4;
}
