/** Fx_UsesAltExplosionColor @ 0x801099D0 (GAME.OVL) [confirmed]
 * Returns 1 if *obj != 0 and the class byte +0x2D (table 0x8011C2FC, index = byte +0x1A of *(*obj+0x50), stride
 * 0x44) is 3 or 7, otherwise 0. Callers: Fx_SpawnShipExplosion, Fx_SpawnExplosionAt, Fx_SpawnSpark,
 * Player_Update, which with 1 use color word 0x8011A068 (0x2E208820, green) instead of 0x8011A064 (0x2E204064,
 * orange): values read from GAME.OVL (base 0x8006C268). What classes 3 and 7 are is not verified.
 */
#include "common.h"

extern u8 *g_ShipTypes;

s32 Fx_UsesAltExplosionColor(void **arg0) {
    s32 result;
    u8 *obj;
    u8 kind;

    obj = *arg0;
    if (obj == NULL) {
        return 0;
    }
    kind = g_ShipTypes[(*(u8 **)(obj + 0x50))[0x1A] * 0x44 + 0x2D];
    result = 0;
    switch (kind) {
    case 3:
    case 7:
        result = 1;
    }
    return result;
}
