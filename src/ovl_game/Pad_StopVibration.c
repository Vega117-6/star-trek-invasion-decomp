#include "common.h"
/** Pad_StopVibration @ 0x80071860 (GAME.OVL) [confirmed]
 * Read: for each player Pad_SetVibration(i,1,0,1) and Pad_UpdateVibration(i); called by Game_Main, pause and
 * ship destruction.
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

M2C_UNK Pad_SetVibration(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Pad_UpdateVibration(s32);                   /* extern */
extern s16 D_80058DCA;

void Pad_StopVibration(void) {
    s32 i;

    for (i = 0; i < D_80058DCA; i++) {
        Pad_SetVibration(i, 1, 0, 1);
        Pad_UpdateVibration(i);
    }
}
