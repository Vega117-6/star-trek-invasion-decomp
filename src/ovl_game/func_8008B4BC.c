#include "common.h"
/** Ship_UpdateWarpJump @ 0x8008B4BC (GAME.OVL) [confirmed]
 * Read: state +0x166==0: +0x54 += 0x44c, accelerates; at 2000000 from camera switches to state 1 (timer
 * +0xb8=+0x58); when the timer expires restores draw and calls Ship_StartWarpIn(param_1, ext+0x54, +0x5c, 0).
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

s32 Math_ApproxDistance3(s32, s32, s32, s32);       /* extern */
M2C_UNK Ship_StartWarpIn(void *, s32, s32, M2C_UNK); /* extern */
M2C_UNK Trail_FreeAll(void *);                      /* extern */
extern M2C_UNK Callback_Nop;
extern M2C_UNK Obj_DrawModel;
extern void *g_CurrentCamera;

void Ship_UpdateWarpJump(void *arg0) {
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v0_2;
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x166);
    switch (temp_v1) {                              /* irregular */
    case 0:
        temp_a0 = M2C_FIELD(arg0, void **, 0);
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) + 0x44C);
        temp_v0 = M2C_FIELD(temp_a0, s32 *, 0x2C);
        M2C_FIELD(temp_a0, s32 *, 0x2C) = (s32) (temp_v0 + (temp_v0 >> 2));
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + ((s32) (M2C_FIELD(arg0, s16 *, 0x110) * ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C) >> 8)) >> 0xC));
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + ((s32) (M2C_FIELD(arg0, s16 *, 0x116) * ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C) >> 8)) >> 0xC));
        temp_a2 = M2C_FIELD(arg0, s32 *, 0x1C) + ((s32) (M2C_FIELD(arg0, s16 *, 0x11C) * ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C) >> 8)) >> 0xC);
        M2C_FIELD(arg0, s32 *, 0x1C) = temp_a2;
        temp_a3 = M2C_FIELD(arg0, s32 *, 0x14);
        if (Math_ApproxDistance3(temp_a3 - M2C_FIELD(g_CurrentCamera, s32 *, 8), M2C_FIELD(arg0, s32 *, 0x18) - M2C_FIELD(g_CurrentCamera, s32 *, 0xC), temp_a2 - M2C_FIELD(g_CurrentCamera, s32 *, 0x10), temp_a3) > 0x1E8480) {
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x4C) != 0) {
                Trail_FreeAll(arg0);
            }
            M2C_FIELD(arg0, u8 *, 0x166) = 1U;
            M2C_FIELD(arg0, M2C_UNK **, 0x40) = &Callback_Nop;
            M2C_FIELD(arg0, s32 *, 0xB8) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            return;
        }
        return;
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, s32 *, 0xB8) - 1;
        M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0_2;
        if (temp_v0_2 <= 0) {
            if (arg0 == M2C_FIELD(g_CurrentCamera, s32 *, 4)) {
                M2C_FIELD(arg0, M2C_UNK **, 0x40) = (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0x44);
            } else if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x168) == 0) {
                M2C_FIELD(arg0, M2C_UNK **, 0x40) = &Obj_DrawModel;
            }
            Ship_StartWarpIn(arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x54), M2C_FIELD(arg0, s32 *, 0x5C), 0);
        }
        break;
    }
}
