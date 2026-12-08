#include "common.h"
/** Asteroid_SetupLargeAsteroid @ 0x800C691C (GAME.OVL) [confirmed]
 * Handler for the names ASTA/ASTB/ASTC/ASTD (table 80116EF0): +0xFC ^=4 |=0x4000000 with bit31 cleared, installs
 * Asteroid_OnDestroyed in +0x50, creates the pool if missing, da86 = model +0x160 of the object, +0x100|=0x1000
 * if +0xD<0; called by Asteroid_HandleNamedObject.
 */

void Asteroid_AllocPool(void);
extern s32 D_8011DA30;
extern s16 D_8011DA86;
void Asteroid_OnDestroyed(void);

void Asteroid_SetupLargeAsteroid(void *arg0) {
    s32 unused[2];
    u8 *ast;
    s32 flags;
    s32 signBit;
    s32 bit;

    signBit = 0x80000000;
    bit = 0x04000000;
    ast = *(u8 **)((u8 *)arg0 + 0x1C);
    flags = *(s32 *)(ast + 0xFC);
    flags = (flags ^ 4) | bit;
    *(s32 *)(ast + 0xFC) = flags;
    if (flags < 0) {
        *(s32 *)(ast + 0xFC) = flags ^ signBit;
    }
    *(void **)(ast + 0x50) = (void *)Asteroid_OnDestroyed;
    if (D_8011DA30 == 0) {
        Asteroid_AllocPool();
    }
    if (D_8011DA86 == 0) {
        D_8011DA86 = *(u16 *)(ast + 0x160);
    }
    if (*(s8 *)(ast + 0xD) < 0) {
        *(s32 *)(ast + 0x100) |= 0x1000;
    }
}
