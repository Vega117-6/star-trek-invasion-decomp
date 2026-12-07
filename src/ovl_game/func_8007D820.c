/** Decoy_Draw @ 0x8007D820 (GAME.OVL) [confirmed]
 * Installed in +0x40 by Weapon_DeployDecoy (8007D5BC): angles +0xE/+0x10/+0x12 = negated owner's +0xD0,
 * Hud_DrawOtherPlayerMarker if the owner is not the camera ship, then Obj_DrawModel.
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

M2C_UNK Hud_DrawOtherPlayerMarker();                /* extern */
M2C_UNK Obj_DrawModel(void *);                      /* extern */
extern void *g_CurrentCamera;

void Decoy_Draw(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0xD0);
    M2C_FIELD(arg0, s16 *, 0xE) = (s16) -(s16) M2C_FIELD(temp_v1, u16 *, 0xE);
    M2C_FIELD(arg0, s16 *, 0x10) = (s16) -(s16) M2C_FIELD(temp_v1, u16 *, 0x10);
    M2C_FIELD(arg0, s16 *, 0x12) = (s16) -(s16) M2C_FIELD(temp_v1, u16 *, 0x12);
    if (temp_v1 != M2C_FIELD(g_CurrentCamera, s32 *, 4)) {
        Hud_DrawOtherPlayerMarker();
    }
    Obj_DrawModel(arg0);
}
