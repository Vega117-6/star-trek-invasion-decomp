/** Mission_FreeData @ 0x800A0088 (GAME.OVL) [confirmed]
 * Called by Game_Main 8006cfec:397 with arg 1: Mem_Free of 80115f9c (only if arg!=0), 8011614c, 80116134,
 * 80116138, 8011613c (cleared except 8011614c); it is the counterpart of Mission_LoadData + Script_Init +
 * Script_AllocStateTables.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_80115F9C;
extern s32 D_80116134;
extern s32 D_80116138;
extern s32 D_8011613C;
extern s32 D_8011614C;

void Mission_FreeData(s32 arg0) {
    if ((D_80115F9C != 0) && (arg0 & 0xFF)) {
        Mem_Free(D_80115F9C);
        D_80115F9C = 0;
    }
    if (D_8011614C != 0) {
        Mem_Free(D_8011614C);
    }
    if (D_80116134 != 0) {
        Mem_Free(D_80116134);
        D_80116134 = 0;
    }
    if (D_80116138 != 0) {
        Mem_Free(D_80116138);
        D_80116138 = 0;
    }
    if (D_8011613C != 0) {
        Mem_Free(D_8011613C);
        D_8011613C = 0;
    }
}
