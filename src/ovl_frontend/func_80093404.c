/** Lib_McrdCloseEvents @ 0x80093404 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: CloseEvent of the 8 card events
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

M2C_UNK CloseEvent(s32);                            /* extern */
s32 EnterCriticalSection();                         /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
extern s32 D_800AFC70;
extern s32 D_800AFC74;
extern s32 D_800AFC78;
extern s32 D_800AFC7C;
extern s32 D_800AFC80;
extern s32 D_800AFC84;
extern s32 D_800AFC88;
extern s32 D_800AFC8C;

void Lib_McrdCloseEvents(void) {
    s32 temp_s0;

    temp_s0 = EnterCriticalSection();
    CloseEvent(D_800AFC70);
    CloseEvent(D_800AFC74);
    CloseEvent(D_800AFC78);
    CloseEvent(D_800AFC7C);
    CloseEvent(D_800AFC80);
    CloseEvent(D_800AFC84);
    CloseEvent(D_800AFC88);
    CloseEvent(D_800AFC8C);
    if (temp_s0 == 1) {
        ExitCriticalSection();
    }
}
