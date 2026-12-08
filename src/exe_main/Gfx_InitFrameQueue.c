#include "common.h"
/** Gfx_InitFrameQueue @ 0x8003D7D4 (SLUS_009.24) [confirmed]
 * Zeroes the state 0x80069788..0x800697E4 (tick handler = Gfx_VSyncTickDefault, 0x80069790=2, interval
 * 0x800697A0=1) and installs DrawSyncCallback(Gfx_DrawSyncHandler) and VSyncCallback(Gfx_VSyncHandler) in a
 * critical section. Called from main.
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

M2C_UNK DrawSyncCallback(M2C_UNK *);                /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK VSyncCallback(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_80069788;
extern s32 D_8006978C;
extern s32 D_80069790;
extern s32 D_80069794;
extern s32 D_80069798;
extern s32 D_8006979C;
extern s32 D_800697A0;
extern s32 D_800697A4;
extern s16 D_800697B0;
extern s16 D_800697B2;
extern s32 D_800697C4;
extern s32 D_800697C8;
extern s16 D_800697CC;
extern s16 D_800697CE;
extern s32 D_800697E0;
extern s32 D_800697E4;
extern M2C_UNK Gfx_VSyncHandler;
extern M2C_UNK Gfx_VSyncTickDefault;
extern M2C_UNK Gfx_DrawSyncHandler;

void Gfx_InitFrameQueue(void) {
    D_80069788 = &Gfx_VSyncTickDefault;
    D_80069790 = 2;
    D_8006978C = 0;
    D_80069794 = 0;
    D_80069798 = 0;
    D_8006979C = 1;
    D_800697A0 = 1;
    D_800697A4 = 0;
    D_800697B0 = 0;
    D_800697B2 = 0;
    D_800697CC = 0;
    D_800697CE = 0;
    D_800697C4 = 0;
    D_800697E0 = 0;
    D_800697C8 = 0;
    D_800697E4 = 0;
    EnterCriticalSection();
    DrawSyncCallback(&Gfx_DrawSyncHandler);
    VSyncCallback(&Gfx_VSyncHandler);
    ExitCriticalSection();
}
