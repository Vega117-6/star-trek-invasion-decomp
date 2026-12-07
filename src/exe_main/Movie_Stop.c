/** Movie_Stop @ 0x80041F84 (SLUS_009.24) [confirmed]
 * Read: clears the queue; with a movie in progress (state 1) sets bit 1 in params+0x12, otherwise frees the
 * nodes; then Movie_FreeFinished. Called from Game_Main and Game_StopMovie.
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

M2C_UNK Cd_Cancel(s32);                             /* extern */
s32 Cd_ReadStatus(s32);                             /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Movie_Draw(M2C_UNK, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK Movie_FreeFinished();                       /* extern */
M2C_UNK Pool_FreeNoLock(s32);                       /* extern */
void *Pool_FromHandle(s32);                         /* extern */
extern void *D_80056C48;
void *D_80056C80;
s32 D_80056C8C;
s32 D_80056C90;

void Movie_Stop(void) {
    s32 temp_v0;
    void *temp_s0;
    void *temp_v1;

    D_80056C8C = 0;
    if (D_80056C90 > 0) {
        EnterCriticalSection();
        temp_v0 = Cd_ReadStatus(D_80056C90);
        switch (temp_v0) {                          /* irregular */
        case 0:
            temp_s0 = M2C_FIELD(Pool_FromHandle(D_80056C90), void **, 0x10);
            Pool_FreeNoLock(M2C_FIELD(temp_s0, s32 *, 0x18));
            Pool_FreeNoLock(M2C_FIELD(temp_s0, s32 *, 0x1C));
            Mem_Free(M2C_FIELD(temp_s0, s32 *, 0x14));
            Cd_Cancel(D_80056C90);
            ExitCriticalSection();
            do {

            } while (Cd_ReadStatus(D_80056C90) != 2);
            D_80056C90 = 0;
            break;
        case 1:
            temp_v1 = M2C_FIELD(D_80056C48, void **, 0x10);
            M2C_FIELD(temp_v1, u16 *, 0x12) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x12) | 1);
            /* fallthrough */
        case 2:
            M2C_FIELD(D_80056C80, u16 *, 8) = (u16) M2C_FIELD(D_80056C80, u16 *, 4);
            ExitCriticalSection();
            if (D_80056C90 > 0) {
                do {
                    Movie_Draw(0, 0, 0);
                } while (D_80056C90 > 0);
            }
            break;
        }
    }
    if (D_80056C90 < 0) {
        Movie_FreeFinished();
    }
}
