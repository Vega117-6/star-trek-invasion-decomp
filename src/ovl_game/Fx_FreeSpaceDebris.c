#include "common.h"
/** Fx_FreeSpaceDebris @ 0x800909FC (GAME.OVL) [confirmed]
 * Verified: Mem_Free(0x8011B7E0) if DAT_80058E04!=0 (set by Fx_CreateSpaceDebrisField); called by Game_Main at
 * shutdown; does not clear the flag.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern M2C_UNK D_80058E02;
extern s32 D_8011B7E0;

void Fx_FreeSpaceDebris(void) {
    if (M2C_FIELD(&D_80058E02, s16 *, 2) != 0) {
        Mem_Free(D_8011B7E0);
    }
}
