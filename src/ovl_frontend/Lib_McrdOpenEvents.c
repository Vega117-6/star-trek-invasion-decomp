#include "common.h"
/** Lib_McrdOpenEvents @ 0x80093208 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: OpenEvent/EnableEvent of the 8 card events (SwCARD/HwCARD) in 0x800AFC70-0x800AFC8C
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

M2C_UNK EnableEvent(s32);                           /* extern */
s32 EnterCriticalSection();                         /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK Lib_McrdClearEvents();                      /* extern */
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern s32 D_800AFC70;
extern s32 D_800AFC74;
extern s32 D_800AFC78;
extern s32 D_800AFC7C;
extern s32 D_800AFC80;
extern s32 D_800AFC84;
extern s32 D_800AFC88;
extern s32 D_800AFC8C;
extern M2C_UNK Lib_McrdLatchSwEvent04;
extern M2C_UNK Lib_McrdLatchSwEvent8000;
extern M2C_UNK Lib_McrdLatchSwEvent100;
extern M2C_UNK Lib_McrdLatchSwEvent2000;
extern M2C_UNK Lib_McrdLatchHwEvent04;
extern M2C_UNK Lib_McrdLatchHwEvent8000;
extern M2C_UNK Lib_McrdLatchHwEvent100;
extern M2C_UNK Lib_McrdLatchHwEvent2000;

void Lib_McrdOpenEvents(void) {
    s32 temp_s0;

    temp_s0 = EnterCriticalSection();
    D_800AFC70 = OpenEvent(0xF4000001, 4, 0x1000, &Lib_McrdLatchSwEvent04);
    D_800AFC74 = OpenEvent(0xF4000001, 0x8000, 0x1000, &Lib_McrdLatchSwEvent8000);
    D_800AFC78 = OpenEvent(0xF4000001, 0x100, 0x1000, &Lib_McrdLatchSwEvent100);
    D_800AFC7C = OpenEvent(0xF4000001, 0x2000, 0x1000, &Lib_McrdLatchSwEvent2000);
    D_800AFC80 = OpenEvent(0xF0000011, 4, 0x1000, &Lib_McrdLatchHwEvent04);
    D_800AFC84 = OpenEvent(0xF0000011, 0x8000, 0x1000, &Lib_McrdLatchHwEvent8000);
    D_800AFC88 = OpenEvent(0xF0000011, 0x100, 0x1000, &Lib_McrdLatchHwEvent100);
    D_800AFC8C = OpenEvent(0xF0000011, 0x2000, 0x1000, &Lib_McrdLatchHwEvent2000);
    EnableEvent(D_800AFC70);
    EnableEvent(D_800AFC74);
    EnableEvent(D_800AFC78);
    EnableEvent(D_800AFC7C);
    EnableEvent(D_800AFC80);
    EnableEvent(D_800AFC84);
    EnableEvent(D_800AFC88);
    EnableEvent(D_800AFC8C);
    Lib_McrdClearEvents();
    if (temp_s0 == 1) {
        ExitCriticalSection();
    }
}
