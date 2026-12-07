/** Fx_InitSortGroups @ 0x80109B7C (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll (0x800D6690): Mem_Alloc(0x1D0) = 29 slots of 0x10 bytes at 0x80121180, zeroes counter
 * +2 of all 29 slots and global 0x801206E8. Slot layout (from Insert/Acquire/Update): +0 flag 'placed this
 * frame', +2 counter, +4 OT pointer, +8 object key, +0xC timer.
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

void *Mem_Alloc(M2C_UNK);                           /* extern */
extern s32 D_801206E8;
extern void *D_80121180;

void Fx_InitSortGroups(void) {
    s32 var_v1;
    void *var_v0;

    var_v0 = Mem_Alloc(0x1D0);
    var_v1 = 0x1C;
    D_80121180 = var_v0;
    do {
        M2C_FIELD(var_v0, s16 *, 2) = 0;
        var_v1 -= 1;
        var_v0 += 0x10;
    } while (var_v1 >= 0);
    D_801206E8 = 0;
}
