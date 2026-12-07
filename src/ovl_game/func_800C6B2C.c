/** Paras_OnDestroyed @ 0x800C6B2C (GAME.OVL) [confirmed]
 * Installed in +0x50 by the handler 800C6AF4 of the paras object (table 80116EF0, disasm: sw 0x6B2C in +0x50 and
 * +0xFC bit31 cleared): Fx_SpawnSpriteBurst(pos +0x14, 0x10E, obj) and Ship_OnDestroyed.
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

M2C_UNK Fx_SpawnSpriteBurst(s32, M2C_UNK, s32);     /* extern */
M2C_UNK Ship_OnDestroyed(s32);                      /* extern */

void Paras_OnDestroyed(s32 arg0) {
    Fx_SpawnSpriteBurst(arg0 + 0x14, 0x10E, arg0);
    Ship_OnDestroyed(arg0);
}
