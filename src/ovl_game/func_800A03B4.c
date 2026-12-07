/** Script_InitHandlerTablesCopy @ 0x800A03B4 (GAME.OVL) [confirmed]
 * Byte-for-byte duplicate of Script_InitHandlerTables. Dead code: no jal and no pointer to 0x800a03b4 in the
 * whole GAME.OVL (scan).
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

s16 Script_CountHandlerEntries(M2C_UNK *);          /* extern */
extern M2C_UNK D_801162AC;
extern M2C_UNK D_801166BC;
extern s16 D_8011C24C;
extern M2C_UNK *D_8011C254;
extern s16 D_8011C2C8;
extern M2C_UNK *D_8011C2CC;

void Script_InitHandlerTablesCopy(void) {
    D_8011C254 = &D_801162AC;
    D_8011C2CC = &D_801166BC;
    D_8011C24C = Script_CountHandlerEntries(&D_801162AC);
    D_8011C2C8 = Script_CountHandlerEntries(D_8011C2CC);
}
