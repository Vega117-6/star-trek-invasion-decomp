/** Fx_UpdateExplosions @ 0x8010AB2C (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll (0x800D6728): for each of the 7 explosions of 0x80121174 with life != 0 calls
 * Fx_InsertSortGroup(group +0x5C, pos +4) and Fx_UpdateDrawExplosion.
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

M2C_UNK Fx_InsertSortGroup(s32, s16 *);             /* extern */
M2C_UNK Fx_UpdateDrawExplosion(s16 *);              /* extern */
extern s16 *D_80121174;

void Fx_UpdateExplosions(void) {
    s16 *var_s0;
    s16 *var_s1;
    s32 var_s2;

    var_s1 = D_80121174;
    var_s2 = 0;
    var_s0 = (s16 *)((u8 *)var_s1 + 4);
    do {
        if (*var_s1 != 0) {
            Fx_InsertSortGroup(M2C_FIELD(var_s0, s32 *, 0x58), var_s0);
            Fx_UpdateDrawExplosion(var_s1);
        }
        var_s2 += 1;
        var_s0 = (s16 *)((u8 *)var_s0 + 0x60);
        var_s1 = (s16 *)((u8 *)var_s1 + 0x60);
    } while (var_s2 < 7);
}
