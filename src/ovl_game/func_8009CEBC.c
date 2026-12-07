/** Path_IsAttackPathRecord @ 0x8009CEBC (GAME.OVL) [confirmed]
 * 1 if the pointer does not belong to section 11 (paths), i.e. it is a section 15 record (attack path); used by
 * Path_FindLinkedNode and Path_FindNextMarker.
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

extern u16 D_8011C24A;
extern u32 D_8011C250;

s32 Path_IsAttackPathRecord(u32 arg0) {
    s32 var_a2;

    var_a2 = 0;
    if ((arg0 < (u32) D_8011C250) || (arg0 >= (u32) (D_8011C250 + (D_8011C24A * 0x44)))) {
        var_a2 = 1;
    }
    return var_a2;
}
