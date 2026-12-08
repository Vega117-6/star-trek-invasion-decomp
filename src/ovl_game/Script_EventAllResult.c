#include "common.h"
/** Script_EventAllResult @ 0x80095AB4 (GAME.OVL) [confirmed]
 * Callback +0x14 of event descriptors 1, 0x10 and 0x11 (pointers to 0x80119A10/0x80119B78/0x80119B90): returns
 * 0x8011C2D8, which Script_DispatchEvent copies into 0x8011C2D4. With 0 only triggers with mode == descriptor+9
 * (1) fire.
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

extern u8 D_8011C2D8;

u8 Script_EventAllResult(void) {
    return D_8011C2D8;
}
