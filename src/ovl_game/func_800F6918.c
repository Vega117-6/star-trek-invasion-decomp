#include "common.h"
/** Pickup_UpdateSpawner @ 0x800F6918 (GAME.OVL) [confirmed]
 * From Game_Main in the 8011A170==2 branch inside the per-viewport loop (so twice per frame): if e7ec<e7ee
 * decrements e7f4 and at zero calls Pickup_SpawnRandom and reloads from e7f6 (900).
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

M2C_UNK Pickup_SpawnRandom();                       /* extern */
extern s16 D_8011E7EC;
extern s16 D_8011E7EE;
extern u16 D_8011E7F4;
extern u16 D_8011E7F6;

void Pickup_UpdateSpawner(void) {
    u16 temp_v0;

    if (D_8011E7EC < D_8011E7EE) {
        temp_v0 = D_8011E7F4 - 1;
        D_8011E7F4 = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            Pickup_SpawnRandom();
            D_8011E7F4 = D_8011E7F6;
        }
    }
}
