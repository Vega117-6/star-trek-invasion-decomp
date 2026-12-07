/** Borg_OnCoreDestroyed @ 0x80108EFC (GAME.OVL) [confirmed]
 * Core callback +0x50 (StartCoreBattle): creates at +0x5C8 an object (model 8011A19A) with CoreRemnant update
 * and shield +0x3C=0x40000000, Fx_InitShipArcs on the core, installs DyingCore with +0xB8=0xB4.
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

M2C_UNK Fx_InitShipArcs(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK *); /* extern */
void *Obj_Create(s16, s32, s32, s32, s32);          /* extern */
extern M2C_UNK Borg_UpdateCoreRemnant;
extern M2C_UNK Borg_UpdateDyingCore;
extern void *D_80117144;
extern s16 D_8011A19A;
extern M2C_UNK D_8011FF20;

void Borg_OnCoreDestroyed(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v1 = M2C_FIELD(D_80117144, void **, 0x5C8);
    temp_v0 = Obj_Create(D_8011A19A, M2C_FIELD(temp_v1, s32 *, 0x14), M2C_FIELD(temp_v1, s32 *, 0x18), M2C_FIELD(temp_v1, s32 *, 0x1C), 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Borg_UpdateCoreRemnant;
    M2C_FIELD(temp_v0, s8 *, 0xD) = -1;
    M2C_FIELD(temp_v0, s32 *, 0x54) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x3C) = 0x40000000;
    M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_v0, s32 *, 0xFC) | 0x20002000);
    Fx_InitShipArcs(arg0, 3, 0x803030, 0x708, 8, &D_8011FF20);
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &Borg_UpdateDyingCore;
    M2C_FIELD(arg0, s32 *, 0xB8) = 0xB4;
}
