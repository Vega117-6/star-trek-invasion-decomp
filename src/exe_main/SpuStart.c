#include "common.h"
/** SpuStart @ 0x8004E528 (SLUS_009.24) [confirmed]
 * Once only: _SpuDataCallback + OpenEvent(0xF0000009,0x20,0x2000) + EnableEvent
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

M2C_UNK EnableEvent(s32);                           /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK _SpuDataCallback(M2C_UNK *);                /* extern */
extern s32 D_80056498;
extern s32 D_80056500;
extern M2C_UNK func_8004DD20;

void SpuStart(void) {
    s32 temp_v0;

    if (D_80056500 == 0) {
        D_80056500 = 1;
        EnterCriticalSection();
        _SpuDataCallback(&func_8004DD20);
        temp_v0 = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        D_80056498 = temp_v0;
        EnableEvent(temp_v0);
        ExitCriticalSection();
    }
}
