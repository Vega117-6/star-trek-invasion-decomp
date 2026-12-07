/** Movie_StartPending @ 0x80041E10 (SLUS_009.24) [confirmed]
 * Read: if no movie is active and one is queued, opens it with Movie_Open(id,1) and clears the queue. Called
 * from Gfx_EndFrame.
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

s32 Movie_Open(s32, M2C_UNK);                       /* extern */
s32 D_80056C8C;
s32 D_80056C90;

void Movie_StartPending(void) {
    if ((D_80056C90 == 0) && (D_80056C8C != 0)) {
        D_80056C90 = Movie_Open(D_80056C8C, 1);
        D_80056C8C = 0;
    }
}
