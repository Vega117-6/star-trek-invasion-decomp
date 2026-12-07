/** Fx_InitImpactFlashes @ 0x8010DF48 (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: Mem_Alloc(0x514) = 25 flashes of 0x34 bytes at 0x80120978 (0x514 = 25*0x34), zeroes
 * life (short +0x20) of each, the ring index 0x80121168 and the activity flag 0x801206EC.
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

s32 Mem_Alloc(M2C_UNK);                             /* extern */
extern s32 D_801206EC;
extern s32 D_80120978;
extern s32 D_80121168;

void Fx_InitImpactFlashes(void) {
    s32 temp_v0;
    s32 var_v1;
    void *var_v0;

    temp_v0 = Mem_Alloc(0x514);
    var_v1 = 0x18;
    D_80120978 = temp_v0;
    var_v0 = temp_v0 + 0x4E0;
    do {
        M2C_FIELD(var_v0, s16 *, 0x20) = 0;
        var_v1 -= 1;
        var_v0 -= 0x34;
    } while (var_v1 >= 0);
    D_80121168 = 0;
    D_801206EC = 0;
}
