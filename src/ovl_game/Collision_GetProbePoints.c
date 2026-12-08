#include "common.h"
/** Collision_GetProbePoints @ 0x800B7198 (GAME.OVL) [confirmed]
 * Rotates the 8011D808 directions of 8011D770 with the ship matrix +0x10C (ApplyMatrixLV) and scales them by
 * 80116D94>>12 around ship+0x14: probe points written to param_1 (16 bytes each); sole caller
 * Collision_ShipVsShip.
 */

typedef struct CollisionProbeSource {
    s32 unk00[5];
    s32 offsetX;
    s32 offsetY;
    s32 offsetZ;
    s32 unk20[59];
    s32 matrix[12];
} CollisionProbeSource;

extern s32 D_8011D808;
extern u8 *D_8011D770;
extern s32 D_80116D94;

void ApplyMatrixLV(void *matrix, void *in, void *out);

void Collision_GetProbePoints(s32 *out, CollisionProbeSource *src) {
    s32 local[3];
    s32 i;

    for (i = 0; i < D_8011D808; i++) {
        s32 scale;
        s32 x;

        ApplyMatrixLV(src->matrix, D_8011D770 + i * 16, local);
        x = local[0];
        scale = D_80116D94;
        out[0] = src->offsetX + ((x * scale) >> 12);
        out[1] = src->offsetY + ((local[1] * scale) >> 12);
        out[2] = src->offsetZ + ((local[2] * scale) >> 12);
        out += 4;
    }
}
