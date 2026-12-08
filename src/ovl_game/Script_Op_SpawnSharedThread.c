#include "common.h"
/** Script_Op_SpawnSharedThread @ 0x8009E2A0 (GAME.OVL) [guessed]
 * Opcode 78 (spawn2) starts a thread of a function2 (shared library, section 12); 0 uses in the files.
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

s32 *Script_AllocThread();                          /* extern */
M2C_UNK Script_StartThread(s32, M2C_UNK, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
extern s32 D_8011613C;
extern s32 D_8011D558;

s32 Script_Op_SpawnSharedThread(u8 **arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;
    u8 *temp_v1;
    void *temp_s0;

    temp_v1 = *arg0;
    *arg0 = temp_v1 + 1;
    temp_s0 = D_8011613C + (*temp_v1 * 8);
    D_8011D558 -= M2C_FIELD(temp_s0, u8 *, 4) * 4;
    temp_v0 = Script_AllocThread();
    memcpy(*temp_v0, D_8011D558, M2C_FIELD(temp_s0, u8 *, 4) * 4);
    Script_StartThread(M2C_FIELD(temp_s0, s32 *, 0), 0, 1, *temp_v0, 0xFF, 0);
    *temp_v0 += M2C_FIELD(temp_s0, u8 *, 4) * 4;
    return arg2;
}
