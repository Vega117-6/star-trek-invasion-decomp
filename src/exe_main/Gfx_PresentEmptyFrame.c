#include "common.h"
/** Gfx_PresentEmptyFrame @ 0x80029F28 (SLUS_009.24) [confirmed]
 * Gfx_BeginFrame, then Gfx_SubmitFrame(0x8005C46C,0,0) without OT, and Gfx_WaitIdle (0x8003DA4C): presents an
 * empty frame; called from Game_Main, Game_PauseMenu, Frontend_RunScreens.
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

M2C_UNK Gfx_BeginFrame();                           /* extern */
s32 Gfx_SubmitFrame(s32, M2C_UNK, M2C_UNK);         /* extern */
s32 Gfx_WaitIdle();                                 /* extern */
extern s32 D_8005C46C;
extern s32 D_8005C470;
extern s32 D_8005C478;

void Gfx_PresentEmptyFrame(void) {
    Gfx_BeginFrame();
    D_8005C470 = Gfx_SubmitFrame(D_8005C46C, 0, 0);
    D_8005C478 = Gfx_WaitIdle();
}
