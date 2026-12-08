#include "common.h"
/** BorgTube_DisableSpinner @ 0x800D15B4 (GAME.OVL) [confirmed]
 * Kills the beam of element+0x60, installs UpdateDisabledSpinner (+0x48) and DrawDisabledSpinner (+0x40) and
 * removes flag 0x4000 from +0xfc; callers ActivateElement (if flag 0x40) and OnSpinnerHit.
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

M2C_UNK Beam_Kill(s32);                             /* extern */
extern M2C_UNK BorgTube_DrawDisabledSpinner;
extern M2C_UNK BorgTube_UpdateDisabledSpinner;

void BorgTube_DisableSpinner(void *arg0, void *arg1) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg1, s32 *, 0x60);
    if (temp_a0 != 0) {
        Beam_Kill(temp_a0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &BorgTube_UpdateDisabledSpinner;
    M2C_FIELD(arg0, M2C_UNK **, 0x40) = &BorgTube_DrawDisabledSpinner;
    M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) & ~0x4000);
}
