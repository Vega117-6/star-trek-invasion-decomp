/** Script_StoreCheckpointIndex @ 0x800A4F04 (GAME.OVL) [confirmed]
 * Counts the significant bits of mask 0x801168e8 (= index of the highest checkpoint) and writes it to script
 * global variable 7 (12-byte record, value at 0x8011c294+0x58); sole caller Script_Cmd_RestoreCheckpoint.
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

extern s32 D_801168E8;
extern void *D_8011C294;

void Script_StoreCheckpointIndex(void) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = D_801168E8;
    var_v1 = 0;
    if (var_v0 != 0) {
        do {
            var_v0 = var_v0 >> 1;
            var_v1 += 1;
        } while (var_v0 != 0);
    }
    M2C_FIELD(D_8011C294, s32 *, 0x58) = var_v1;
}
