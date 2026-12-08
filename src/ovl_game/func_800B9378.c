#include "common.h"
/** Collision_ImpactPointToWorld @ 0x800B9378 (GAME.OVL) [confirmed]
 * Adds param_2 to g8011d7b8..c0, rotates with ApplyMatrixLV(obj+0x10c), scales by the signed byte obj+0xd
 * (negative >>, positive <<) and adds the position obj+0x14..0x1c: local to world; no direct caller in the
 * decompiled code.
 */

extern void ApplyMatrixLV(void *, s32 *, s32 *);
extern s32 D_8011D7B8[];
extern s32 D_8011D7BC;
extern s32 D_8011D7C0;

void Collision_ImpactPointToWorld(u8 *obj, s32 *point) {
    s32 shift;

    D_8011D7B8[0] = D_8011D7B8[0] + point[0];
    D_8011D7B8[1] = D_8011D7B8[1] + point[1];
    D_8011D7B8[2] = D_8011D7B8[2] + point[2];
    ApplyMatrixLV(obj + 0x10C, D_8011D7B8, D_8011D7B8);
    if (*(s8 *)(obj + 0xD) >= 0) {
        D_8011D7B8[0] = D_8011D7B8[0] << *(s8 *)(obj + 0xD);
        D_8011D7B8[1] = D_8011D7B8[1] << *(s8 *)(obj + 0xD);
        D_8011D7B8[2] = D_8011D7B8[2] << *(s8 *)(obj + 0xD);
    } else {
        shift = __builtin_abs(*(s8 *)(obj + 0xD));
        D_8011D7B8[0] = D_8011D7B8[0] >> shift;
        D_8011D7B8[1] = D_8011D7B8[1] >> shift;
        D_8011D7B8[2] = D_8011D7B8[2] >> shift;
    }
    D_8011D7B8[0] = D_8011D7B8[0] + *(s32 *)(obj + 0x14);
    D_8011D7BC = D_8011D7BC + *(s32 *)(obj + 0x18);
    D_8011D7C0 = D_8011D7C0 + *(s32 *)(obj + 0x1C);
}
