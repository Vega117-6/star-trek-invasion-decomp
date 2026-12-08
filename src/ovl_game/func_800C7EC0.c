#include "common.h"
/** NamedObj_SetupHColA @ 0x800C7EC0 (GAME.OVL) [confirmed]
 * Handler for the name 'HCOLA' (0x80116f48): saves the entity in 0x80058db8, turns off two parts, sets 0x800000
 * in +0x104 and calls 0x80112838.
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

M2C_UNK Ai_StartCloakAttack(void *, void *);        /* extern */
extern void *D_80058DB8;

void NamedObj_SetupHColA(void *arg0) {
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a1_3;

    D_80058DB8 = M2C_FIELD(arg0, void **, 0x1C);
    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_a1, s32 *, 0x10) = (s32) (M2C_FIELD(temp_a1, s32 *, 0x10) & ~1);
    temp_a1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_a1_2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_a1_2, s32 *, 0x10) & ~2);
    temp_a1_3 = M2C_FIELD(arg0, void **, 0x1C);
    M2C_FIELD(temp_a1_3, s32 *, 0x104) = (s32) (M2C_FIELD(temp_a1_3, s32 *, 0x104) | 0x800000);
    Ai_StartCloakAttack(M2C_FIELD(arg0, void **, 0x1C), temp_a1_3);
}
