#include "common.h"
/** Script_EventAllBegin @ 0x80095A60 (GAME.OVL) [confirmed]
 * Callback +0xC of event descriptors 1, 0x10 and 0x11 (pointers to 0x80119A08/0x80119B70/0x80119B88): sets
 * 0x8011C2D8 = 1 and returns 1. Opens the 'all members' aggregation.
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

extern s8 D_8011C2D8;

s32 Script_EventAllBegin(void) {
    D_8011C2D8 = 1;
    return 1;
}
