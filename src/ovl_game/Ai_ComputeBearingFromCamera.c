#include "common.h"
/** Ai_ComputeBearingFromCamera @ 0x8007E31C (GAME.OVL) [guessed]
 * Same formula as Ai_ComputeBearing with matrix 8011E1AC, writes 8011B408/0C/10; sole caller
 * Reticle_DrawCrosshairAndPointer; nobody writes 8011E1AC in the decompile, so it is not proven to be the
 * camera.
 */

extern s32 ApplyTransposeMatrixLV(void *, s32 *, s32 *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern s32 ratan2(s32, s32);
extern u8 D_8011E1AC[];
extern s32 D_8011B408;
extern s32 D_8011B40C;
extern s32 D_8011B410;

void Ai_ComputeBearingFromCamera(u8 *ship, s32 *target) {
    s32 d[3];
    s32 l[3];

    d[0] = target[0] - *(s32 *)(ship + 0x14);
    d[1] = target[1] - *(s32 *)(ship + 0x18);
    d[2] = target[2] - *(s32 *)(ship + 0x1C);
    ApplyTransposeMatrixLV(D_8011E1AC, d, l);
    D_8011B408 = Math_ApproxDistance3(d[0], d[1], d[2]);
    D_8011B40C = ratan2(l[0], l[2]);
    D_8011B410 = ratan2(-l[1], abs(l[2]));
}
