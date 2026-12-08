#include "common.h"
/** Mission_AverageDamagePercent @ 0x80095A00 (GAME.OVL) [confirmed]
 * Callback +0x14 of event descriptor 0 (pointer to 0x801199F8): divides 0x8011C2B4 and 0x8011C266 by the number
 * of members (*a2) and writes the averages into args[1]/args[2] (a1+4, a1+8), returns 1; so the group and
 * composite 'ShotAt' triggers always fire. Not a function in Ghidra.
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

extern u16 D_8011C266;
extern u16 D_8011C2B4;

s32 Mission_AverageDamagePercent(s32 arg0, void *arg1, u16 *arg2) {
    M2C_FIELD(arg1, u32 *, 4) = (u32) ((u16) D_8011C2B4 / (u16) *arg2);
    M2C_FIELD(arg1, u32 *, 8) = (u32) ((u16) D_8011C266 / (u16) *arg2);
    return 1;
}
