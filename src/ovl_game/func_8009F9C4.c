#include "common.h"
/** Script_SetTriggerEnabled @ 0x8009F9C4 (GAME.OVL) [confirmed]
 * Writes +0x14 of the trigger (read by Script_ScanNodeTriggers) and, if enabling, reloads counter +0x19 from
 * +0x1a ('N times' mode); only caller command 4 (8009f87c).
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

void Script_SetTriggerEnabled(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x14) = arg1;
    if (arg1 & 0xFF) {
        M2C_FIELD(arg0, u8 *, 0x19) = (u8) M2C_FIELD(arg0, u8 *, 0x1A);
    }
}
