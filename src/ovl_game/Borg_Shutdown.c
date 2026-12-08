#include "common.h"
/** Borg_Shutdown @ 0x800D35E0 (GAME.OVL) [confirmed]
 * Calls BorgTube_FreeElements on tubes 8011de08 and 8011dd58, zeroes DAT_80058de4 and Mem_Free of 80117144
 * (without zeroing the pointer); called by Game_Main at shutdown.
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

M2C_UNK BorgTube_FreeElements(M2C_UNK *);           /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
extern M2C_UNK D_80058DE2;
extern s32 D_80117144;
extern M2C_UNK D_8011DD58;
extern M2C_UNK D_8011DE08;

void Borg_Shutdown(void) {
    BorgTube_FreeElements(&D_8011DE08);
    BorgTube_FreeElements(&D_8011DD58);
    M2C_FIELD(&D_80058DE2, s16 *, 2) = 0;
    if (D_80117144 != 0) {
        Mem_Free(D_80117144);
    }
}
