#include "common.h"
/** Databank_ToggleWidgets @ 0x8007DA74 (FRONTEND.OVL) [confirmed]
 * Read: toggles bit 2 (hidden) on the six widgets of Databank_Close.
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

void Databank_ToggleWidgets(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;

    temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x1FCC);
    M2C_FIELD(temp_v1, u16 *, 4) = (u16) (M2C_FIELD(temp_v1, u16 *, 4) ^ 2);
    temp_v1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x12AC);
    M2C_FIELD(temp_v1_2, u16 *, 4) = (u16) (M2C_FIELD(temp_v1_2, u16 *, 4) ^ 2);
    temp_v1_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x95C);
    M2C_FIELD(temp_v1_3, u16 *, 4) = (u16) (M2C_FIELD(temp_v1_3, u16 *, 4) ^ 2);
    temp_v1_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x94C);
    M2C_FIELD(temp_v1_4, u16 *, 4) = (u16) (M2C_FIELD(temp_v1_4, u16 *, 4) ^ 2);
    temp_v1_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x93C);
    M2C_FIELD(temp_v1_5, u16 *, 4) = (u16) (M2C_FIELD(temp_v1_5, u16 *, 4) ^ 2);
    temp_v1_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x92C);
    M2C_FIELD(temp_v1_6, u16 *, 4) = (u16) (M2C_FIELD(temp_v1_6, u16 *, 4) ^ 2);
}
