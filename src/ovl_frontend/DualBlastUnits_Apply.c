#include "common.h"
/** DualBlastUnits_Apply @ 0x8007FE58 (FRONTEND.OVL) [guessed]
 * RENAMED: entry 0x114 -> option +0x28 = 1, otherwise 0 (0x8005BD44, default 1 from 0x800294F0).
 * Mission_ActivateObject (GAME 0x800A0D48) in versus (flag 0x8011DAF6 set by Versus_Init) skips creating the
 * ship objects of type 0x14-0x16 (blast/kickback unit, ships.md) if the option is 0. Name deduced from the type:
 * remains a guess; Screen_DualOption28_Handler should be renamed accordingly.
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

void DualBlastUnits_Apply(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s16 *, 0x10) == 0x114) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x28) = 1;
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x28) = 0;
}
