/** Model_FreeAll @ 0x8002AAC4 (SLUS_009.24) [confirmed]
 * Model_FreeSlot for the first 0x800569EC slots (counter in RAM, not scratchpad), then Trk_FreeMeshTable (now
 * Model_FreeMeshTable) and Model_FreeTextureTables (0x8002E350). Called from Game_Main, Databank_FreeModels,
 * MissionSelect_Close and others.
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

M2C_UNK Model_FreeMeshTable();                      /* extern */
M2C_UNK Model_FreeSlot(s32);                        /* extern */
M2C_UNK Model_FreeTextureTables();                  /* extern */
s32 D_800569EC;

void Model_FreeAll(void) {
    s32 unused[2];
    s32 var_s0;

    var_s0 = 0;
    if (D_800569EC > 0) {
        do {
            Model_FreeSlot(var_s0);
            var_s0 += 1;
        } while (var_s0 < D_800569EC);
    }
    Model_FreeMeshTable();
    Model_FreeTextureTables();
}
