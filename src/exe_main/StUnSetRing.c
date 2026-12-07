/** StUnSetRing @ 0x800473E0 (SLUS_009.24) [guessed]
 * removes the streaming data/ready callbacks in a critical section and zeroes the CD registers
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

M2C_UNK CdDataCallback(M2C_UNK);                    /* extern */
M2C_UNK CdReadyCallback(M2C_UNK);                   /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK Lib_StDataCallback(M2C_UNK);                /* extern */
M2C_UNK Lib_StSetCallback(M2C_UNK);                 /* extern */
extern s32 D_8004FC08;
extern s8 *D_8004FF60;
extern s8 *D_8004FF6C;

void StUnSetRing(void) {
    EnterCriticalSection();
    if (D_8004FC08 == 1) {
        Lib_StDataCallback(0);
        Lib_StSetCallback(0);
    } else {
        CdDataCallback(0);
        CdReadyCallback(0);
    }
    *D_8004FF60 = 0;
    *D_8004FF6C = 0;
    ExitCriticalSection();
}
