/** Mission_GetNodeIndex @ 0x80096A48 (GAME.OVL) [confirmed]
 * Returns (p - 0x8011C29C) >> 3 & 0xFFFF, the index of a node in the section 8 table (step 8). No jal and no
 * pointer to it in the overlay: dead code. Not a function in Ghidra.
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

extern s32 D_8011C29C;

s32 Mission_GetNodeIndex(s32 arg0) {
    return ((u32) (arg0 - D_8011C29C) >> 3) & 0xFFFF;
}
