#include "common.h"
/** Script_StartAutoThread @ 0x8009D860 (GAME.OVL) [confirmed]
 * param_1 = section 9 function entry (table 8011c2f4, step 0x1c), not an object: if u16 +0xa != 0xFFFF starts
 * 8011c2b0+off*2 with id = Mission_GetScriptEntryIndex. Script_Init calls it for entries with bit 0 of byte +0xc
 * set (automatic start, docs 3.4).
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

s32 Mission_GetScriptEntryIndex();                  /* extern */
M2C_UNK Script_StartThread(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_8011C2B0;

void Script_StartAutoThread(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0xA) != 0xFFFF) {
        Script_StartThread(D_8011C2B0 + (M2C_FIELD(arg0, u16 *, 0xA) * 2), 0, 1, 0, Mission_GetScriptEntryIndex() & 0xFF, 0);
    }
}
