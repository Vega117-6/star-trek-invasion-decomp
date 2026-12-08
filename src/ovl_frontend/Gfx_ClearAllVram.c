#include "common.h"
/** Gfx_ClearAllVram @ 0x8007A324 (FRONTEND.OVL) [confirmed]
 * Mem_Alloc(0x40000) zeroed and loaded (0x80029F74) into the four 512x256 VRAM quadrants, then restores DISPENV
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

M2C_UNK Gfx_SetFrameInterval(M2C_UNK);              /* extern */
M2C_UNK Gfx_SubmitFrame(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Gfx_WaitIdle();                             /* extern */
s32 Mem_Alloc(M2C_UNK);                             /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK SetDefDispEnv(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Tim_LoadToRect(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK memset_80042F00(s32, M2C_UNK, M2C_UNK);     /* extern */

void Gfx_ClearAllVram(void) {
    s32 sp18[5];
    s32 temp_v0;

    SetDefDispEnv((void *)sp18, 0, 0, 0x200, 0x100);
    temp_v0 = Mem_Alloc(0x40000);
    memset_80042F00(temp_v0, 0, 0x40000);
    Gfx_SetFrameInterval(1);
    Gfx_SubmitFrame((M2C_UNK *)-1, 0, 0);
    Gfx_WaitIdle();
    Tim_LoadToRect(temp_v0, 0, 0, 0x200, 0x100);
    Tim_LoadToRect(temp_v0, 0, 0x100, 0x200, 0x100);
    Tim_LoadToRect(temp_v0, 0x200, 0, 0x200, 0x100);
    Tim_LoadToRect(temp_v0, 0x200, 0x100, 0x200, 0x100);
    Mem_Free(temp_v0);
    Gfx_SubmitFrame((void *)sp18, 0, 0);
}
