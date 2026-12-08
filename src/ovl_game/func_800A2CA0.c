#include "common.h"
/** Script_Cmd_SpawnWreck @ 0x800A2CA0 (GAME.OVL) [confirmed]
 * Cmd 54, 2 args: ship class model of object a0 (Mission_FindModel on 8011c2fc+class*0x44), then
 * Fx_SpawnWreckageChunk(pos, a1*30, model, 0, +0x08 of the class). 1 use (MISS10B WarpPlasma, 0).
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

M2C_UNK Fx_SpawnWreckageChunk(void *, s32, s16, M2C_UNK, s32); /* extern */
s16 Mission_FindModel(s32);                         /* extern */
M2C_UNK Mission_NopPreSpawnHook(void *, M2C_UNK);   /* extern */
extern s16 D_8011A190[];
extern s32 g_ShipTypes;

s32 Script_Cmd_SpawnWreck(s32 arg0, void *arg1) {
    s32 temp_s3;
    void *temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg1, void **, 0);
    temp_s1 = g_ShipTypes + (M2C_FIELD(temp_s2, u8 *, 0x1A) * 0x44);
    temp_s3 = M2C_FIELD(arg1, s32 *, 4);
    D_8011A190[0] = Mission_FindModel(M2C_FIELD(temp_s1, s32 *, 0));
    Mission_NopPreSpawnHook(temp_s2, 0xF);
    Fx_SpawnWreckageChunk(temp_s2 + 8, temp_s3 * 0x1E, D_8011A190[0], 0, (s32) M2C_FIELD(temp_s1, s16 *, 8));
    return 1;
}
