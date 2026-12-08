#include "common.h"
/** Snd_ResetWarbleLoop @ 0x800CD284 (GAME.OVL) [confirmed]
 * Read: zeroes 0x80117140 and the voices, picks random phases 0..0xFFF for 0x8011DD10 and 0x8011DB18; called by
 * Snd_InitGameAudio and Snd_StopWarbleLoop.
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

s32 Math_RandRange(M2C_UNK, M2C_UNK);               /* extern */
extern s32 D_80117140;
extern s32 D_8011DB18;
extern s32 D_8011DD10;
extern s32 D_8011DD20;

void Snd_ResetWarbleLoop(void) {
    s32 *var_s0;
    s32 *var_s1;
    s32 *var_s2;
    s32 var_s3;

    var_s3 = 0;
    var_s2 = &D_8011DB18;
    var_s1 = &D_8011DD10;
    var_s0 = &D_8011DD20;
    D_80117140 = 0;
    do {
        *var_s0 = 0;
        *var_s1 = Math_RandRange(0, 0xFFF);
        *var_s2 = Math_RandRange(0, 0xFFF);
        var_s2 = (s32 *)((u8 *)var_s2 + 4);
        var_s1 = (s32 *)((u8 *)var_s1 + 4);
        var_s3 += 1;
        var_s0 = (s32 *)((u8 *)var_s0 + 4);
    } while (var_s3 < 4);
}
