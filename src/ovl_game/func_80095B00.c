/** Script_EventAllVisibleMember @ 0x80095B00 (GAME.OVL) [confirmed]
 * Callback +0x10 of event descriptor 0x11 (pointer to 0x80119B8C): clears 0x8011C2D8 if a member still has
 * entity+0xFC & 0x10. The group 'reappeared' trigger fires only when all are visible.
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

extern u8 D_8011C2D8;

s32 Script_EventAllVisibleMember(s32 arg0, void *arg1) {
    u8 var_v0;

    if (D_8011C2D8 != 0) {
        if (!(M2C_FIELD(M2C_FIELD(arg1, void **, 0x1C), s32 *, 0xFC) & 0x10)) {
            var_v0 = D_8011C2D8 & 1;
        } else {
            var_v0 = 0;
        }
        D_8011C2D8 = var_v0;
    }
    return 1;
}
