#include "common.h"
/** Obj_AttachTo @ 0x8008B6BC (GAME.OVL) [confirmed]
 * First free entry of 0x8011b800 (45 x 0x2c): +0 active, +2 matrix flag param_3, +4 local offset (child-parent
 * position difference +0x14 rotated with ApplyTransposeMatrixLV of the parent matrix +0x10c), +0x10 child, +0x14
 * parent, +0x18 relative matrix via Math_MulMatrixTransposeLeft.
 */

typedef struct Attach {
    s16 used;
    s16 mode;
    s32 off[3];
    void *obj;
    void *parent;
    s16 mat[10];
} Attach;

extern Attach D_8011B800[];
void ApplyTransposeMatrixLV(s32 m, s16 *a, s16 *b, void *c);
void Math_MulMatrixTransposeLeft(void *a, void *b, void *c);

void Obj_AttachTo(u8 *obj, u8 *parent, s32 mode) {
    Attach *a;
    s32 i;

    for (a = D_8011B800, i = 0; i < 45; i++, a++) {
        if (a->used == 0) {
            a->used = 1;
            a->obj = obj;
            a->parent = parent;
            a->mode = mode;
            a->off[0] = *(s32 *)(obj + 0x14) - *(s32 *)(parent + 0x14);
            a->off[1] = *(s32 *)(obj + 0x18) - *(s32 *)(parent + 0x18);
            a->off[2] = *(s32 *)(obj + 0x1C) - *(s32 *)(parent + 0x1C);
            ApplyTransposeMatrixLV((s32)(parent + 0x10C), (s16 *)a + 2, (s16 *)a + 2, parent);
            if (mode != 0) {
                Math_MulMatrixTransposeLeft(obj + 0x10C, parent + 0x10C, a->mat);
            }
            return;
        }
    }
}
