#include "common.h"
/** Ai_DrawCapturedShip @ 0x800A8D5C (GAME.OVL) [confirmed]
 * Draw of the captured ship: copies the rotation matrix, scales it with Math_ScaleMatrixRot (scale
 * obj_capture+0x54+0x1A = +0x6E of the beam) and Obj_DrawModel, then restores.
 */

extern void Math_CopyMatrixRot(void *src, void *dst);
extern void Math_ScaleMatrixRot(void *src, void *dst, s16 scale);
extern void Obj_DrawModel(void *obj);
extern void *D_8011D5C8;

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void Ai_DrawCapturedShip(void *obj) {
    s16 rot[16];
    void *part;

    D_8011D5C8 = (u8 *)FIELD(obj, void *, 0xD0) + 0x54;
    part = (u8 *)obj + 0x10C;
    Math_CopyMatrixRot(part, rot);
    Math_ScaleMatrixRot(rot, part, FIELD(D_8011D5C8, s16, 0x1A));
    Obj_DrawModel(obj);
    Math_CopyMatrixRot(rot, part);
}
