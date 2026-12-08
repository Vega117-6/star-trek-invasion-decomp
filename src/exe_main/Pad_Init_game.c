#include "common.h"
/** Pad_Init @ 0x80037914 (SLUS_009.24) [confirmed]
 * Read: PadInitDirect(0x80066938,0x80066960), PadStartCom, clears 8 bytes of actuators (0x80056B94..9B),
 * Pad_InitActuators. Only caller: main.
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

M2C_UNK PadInitDirect(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK PadStartCom();                              /* extern */
M2C_UNK Pad_InitActuators();                        /* extern */
s8 D_80056A7A;
s8 D_80056B94;
s8 D_80056B95;
s8 D_80056B96;
s8 D_80056B97;
s8 D_80056B98;
s8 D_80056B99;
s8 D_80056B9A;
s8 D_80056B9B;
extern M2C_UNK D_80066938;
extern M2C_UNK D_80066960;

void Pad_Init(void) {
    PadInitDirect(&D_80066938, &D_80066960);
    PadStartCom();
    D_80056A7A = 1;
    D_80056B94 = 0;
    D_80056B95 = 0;
    D_80056B96 = 0;
    D_80056B97 = 0;
    D_80056B98 = 0;
    D_80056B99 = 0;
    D_80056B9A = 0;
    D_80056B9B = 0;
    Pad_InitActuators();
    D_80056A7A = 1;
}
