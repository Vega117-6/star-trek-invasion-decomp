/** Movie_SaveCallbacks @ 0x800906CC (FRONTEND.OVL) [confirmed]
 * Saves the current callbacks (VSync, DrawSync, CD) in +0x68..+0x7C, replacing them, and installs param_2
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

s32 CdDataCallback(M2C_UNK);                        /* extern */
s32 CdReadCallback(M2C_UNK);                        /* extern */
s32 CdReadyCallback(M2C_UNK);                       /* extern */
s32 CdSyncCallback(M2C_UNK);                        /* extern */
s32 DrawSyncCallback(M2C_UNK);                      /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 VSyncCallback(M2C_UNK);                         /* extern */

void Movie_SaveCallbacks(void *arg0, M2C_UNK arg1) {
    EnterCriticalSection();
    M2C_FIELD(arg0, s32 *, 0x68) = VSyncCallback(arg1);
    M2C_FIELD(arg0, s32 *, 0x6C) = DrawSyncCallback(0);
    M2C_FIELD(arg0, s32 *, 0x70) = CdDataCallback(0);
    M2C_FIELD(arg0, s32 *, 0x74) = CdReadCallback(0);
    M2C_FIELD(arg0, s32 *, 0x78) = CdReadyCallback(0);
    M2C_FIELD(arg0, s32 *, 0x7C) = CdSyncCallback(0);
    ExitCriticalSection();
}
