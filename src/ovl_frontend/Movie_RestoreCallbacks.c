#include "common.h"
/** Movie_RestoreCallbacks @ 0x8009074C (FRONTEND.OVL) [confirmed]
 * Restores the callbacks saved by Movie_SaveCallbacks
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

M2C_UNK CdDataCallback(s32);                        /* extern */
M2C_UNK CdReadCallback(s32);                        /* extern */
M2C_UNK CdReadyCallback(s32);                       /* extern */
M2C_UNK CdSyncCallback(s32);                        /* extern */
M2C_UNK DrawSyncCallback(s32);                      /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK VSyncCallback(s32);                         /* extern */

void Movie_RestoreCallbacks(void *arg0) {
    EnterCriticalSection();
    VSyncCallback(M2C_FIELD(arg0, s32 *, 0x68));
    DrawSyncCallback(M2C_FIELD(arg0, s32 *, 0x6C));
    CdDataCallback(M2C_FIELD(arg0, s32 *, 0x70));
    CdReadCallback(M2C_FIELD(arg0, s32 *, 0x74));
    CdReadyCallback(M2C_FIELD(arg0, s32 *, 0x78));
    CdSyncCallback(M2C_FIELD(arg0, s32 *, 0x7C));
    ExitCriticalSection();
}
