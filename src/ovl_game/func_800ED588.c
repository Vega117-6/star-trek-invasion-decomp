#include "common.h"
/** Shield_InitHits @ 0x800ED588 (GAME.OVL) [confirmed]
 * Mem_Alloc(2000) in 8011e54c = 20 slots of 100 bytes with +0 zeroed, 8011e544=0 (no dome), reciprocals
 * 0x1000000/x of the half-axes 80118fb4/6/8 in 8011e550/2/4; called from Game_Main.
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

s32 Mem_Alloc(M2C_UNK);                             /* extern */
extern s16 D_80118FB4;
extern s16 D_80118FB6;
extern s16 D_80118FB8;
extern s32 D_8011E544;
extern s32 D_8011E54C;
extern s16 D_8011E550;
extern s16 D_8011E552;
extern s16 D_8011E554;

void Shield_InitHits(void) {
    s16 *var_v0;
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = Mem_Alloc(0x7D0);
    var_v1 = 0x13;
    D_8011E54C = temp_v0;
    var_v0 = temp_v0 + 0x76C;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 = (s16 *)((u8 *)var_v0 - 0x64);
    } while (var_v1 >= 0);
    D_8011E544 = 0;
    D_8011E550 = (s16) (0x01000000 / (s16) D_80118FB4);
    D_8011E552 = (s16) (0x01000000 / (s16) D_80118FB6);
    D_8011E554 = (s16) (0x01000000 / (s16) D_80118FB8);
}
