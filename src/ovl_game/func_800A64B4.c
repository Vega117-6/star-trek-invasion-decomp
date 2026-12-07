/** Ai_UpdateFollowObject @ 0x800A64B4 (GAME.OVL) [confirmed]
 * Update of order 63: copies every frame the position of the entity of object ext+0x54 (obj+0x1C -> +0x14..0x1C)
 * into obj+0xAC..0xB4 and calls Ai_UpdateMoveTo.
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

M2C_UNK Ai_UpdateMoveTo();                          /* extern */

void Ai_UpdateFollowObject(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xAC) = (s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void **, 0x54), void **, 0x1C), s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void **, 0x54), void **, 0x1C), s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0xB4) = (s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void **, 0x54), void **, 0x1C), s32 *, 0x1C);
    Ai_UpdateMoveTo();
}
