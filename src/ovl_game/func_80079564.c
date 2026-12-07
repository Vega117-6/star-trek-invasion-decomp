/** Player_PlayNoEnergySound @ 0x80079564 (GAME.OVL) [confirmed]
 * With 1 player (80058dca==1) and at least 0xf0 frames from 80059030, queues Voice_Queue(0x956); called by
 * Player_UpdateFlight and Player_UpdateManeuverSlot when out of energy (state+0x124 at zero).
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

M2C_UNK Voice_Queue(M2C_UNK);                       /* extern */
extern s32 g_FrameCounter;
extern s16 D_80058DCA;
extern M2C_UNK D_80058E1A;

void Player_PlayNoEnergySound(void) {
    if ((D_80058DCA == 1) && ((g_FrameCounter - M2C_FIELD(&D_80058E1A, s32 *, 0x216)) >= 0xF1)) {
        Voice_Queue(0x956);
        M2C_FIELD(&D_80058E1A, s32 *, 0x216) = (s32) g_FrameCounter;
    }
}
