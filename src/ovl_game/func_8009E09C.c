/** Script_Op_SpawnThread @ 0x8009E09C (GAME.OVL) [confirmed]
 * Opcode 77 (0x4D; entry 80116284): u8 index in table 80116138; if the ptr is non-null pops argc words,
 * allocates a thread, copies the arguments (memcpy), starts it with trigger id = index (thread+0x8f) and
 * advances its stack by argc*4. Name aligned with Script_Op_*.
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

s32 *Script_AllocThread();                          /* extern */
M2C_UNK Script_StartThread(s32, s32 *, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
extern s32 D_80116138;
extern s32 D_8011D558;

s32 Script_Op_SpawnThread(u8 **arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;
    u8 *temp_v1;
    u8 temp_s2;
    void *temp_s1;

    temp_v1 = *arg0;
    *arg0 = temp_v1 + 1;
    temp_s2 = *temp_v1;
    temp_s1 = D_80116138 + (temp_s2 * 8);
    if (M2C_FIELD(temp_s1, s32 *, 0) != 0) {
        D_8011D558 -= M2C_FIELD(temp_s1, u8 *, 4) * 4;
        temp_v0 = Script_AllocThread();
        memcpy(*temp_v0, D_8011D558, M2C_FIELD(temp_s1, u8 *, 4) * 4);
        Script_StartThread(M2C_FIELD(temp_s1, s32 *, 0), temp_v0, 1, *temp_v0, (s32) temp_s2, 0);
        *temp_v0 += M2C_FIELD(temp_s1, u8 *, 4) * 4;
    }
    return arg2;
}
