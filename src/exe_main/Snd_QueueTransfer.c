/** Snd_QueueTransfer @ 0x8003E18C (SLUS_009.24) [confirmed]
 * Read: marks the transfer (state 1), queues it in a critical section and, if the queue was empty, calls
 * Snd_StartTransfer. Called from Snd_UploadSamples.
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

M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK Snd_StartTransfer(void *);                  /* extern */
void *D_80056C30;
void *D_80056C34;

void Snd_QueueTransfer(void *arg0) {
    void *temp_v0;

    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    EnterCriticalSection();
    if (D_80056C34 == NULL) {
        ExitCriticalSection();
        D_80056C30 = arg0;
        D_80056C34 = arg0;
        Snd_StartTransfer(arg0);
        return;
    }
    temp_v0 = D_80056C30;
    D_80056C30 = arg0;
    M2C_FIELD(temp_v0, void **, 4) = arg0;
    ExitCriticalSection();
}
