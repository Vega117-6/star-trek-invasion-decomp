/** Boss_Init @ 0x80101F70 (GAME.OVL) [confirmed]
 * memset 0x2C on boss data 8011FCA0 and 0xA0 on groups 8011FCE8, zeroes 8011FCE4, 8011FC9C and 8011FC98; called
 * from Game_Main (8006CFEC).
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

M2C_UNK memset_80042F00(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s8 D_8011FC98;
extern s32 D_8011FC9C;
extern M2C_UNK D_8011FCA0;
extern s16 D_8011FCE4;
extern M2C_UNK D_8011FCE8;

void Boss_Init(void) {
    memset_80042F00(&D_8011FCA0, 0, 0x2C);
    memset_80042F00(&D_8011FCE8, 0, 0xA0);
    D_8011FCE4 = 0;
    D_8011FC9C = 0;
    D_8011FC98 = 0;
}
