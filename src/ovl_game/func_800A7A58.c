/** Ai_UpdateFollowPathOrder @ 0x800A7A58 (GAME.OVL) [confirmed]
 * Update of order 9: with obj+0x65 == 2 Ai_FollowPath; with state > 2 Ai_FinishOrder and
 * Script_RaiseEventType4(object, node record 8011C310 + id*0x24) = end-of-path event.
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

M2C_UNK Ai_FinishOrder(void *);                     /* extern */
M2C_UNK Ai_FollowPath();                            /* extern */
M2C_UNK Script_RaiseShipReached(s32, s32);          /* extern */
extern s32 D_8011C310;

void Ai_UpdateFollowPathOrder(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, u8 *, 0x65) == 2) {
        Ai_FollowPath();
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x65) >= 3U) {
        Ai_FinishOrder(arg0);
        temp_v1 = M2C_FIELD(arg0, void **, 0);
        Script_RaiseShipReached(M2C_FIELD(temp_v1, s32 *, 0x50), D_8011C310 + (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x54), u16 *, 4) * 0x24));
    }
}
