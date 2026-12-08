#include "common.h"
/** Fx_DrawWarpGateOrbiters @ 0x800F9640 (GAME.OVL) [confirmed]
 * Draw callback of Fx_CreateWarpGate. Walks the orbiting points from 0x8011E804 (stride 0x14, count 0x8011E852),
 * builds the orientation from the gate center and local Z axis, applies the point's scale and draws the model
 * given at 0x8011E850.
 */

void Math_LookAtMatrix(s32 *, s32 *, s32 *);
void Math_RotateMatrixZ(s32 *, s32 *, s16);
void Model_DrawAt(s16, void *, s32 *, s32, s32, s32, s32);

typedef struct Item {
    s32 x, y, z;
    s16 pad[3];
    s16 rot;
} Item;

typedef struct Group {
    Item items[3];
    s16 pad[8];
    s16 model;
    s16 count;
} Group;

extern s16 D_80058DCC;
extern u8 D_8005BF2C[];
extern s16 D_8011C36C;
extern Group D_8011E804;

void Fx_DrawWarpGateOrbiters(u8 *obj) {
    s32 mtx[8];
    s32 delta[4];
    s32 angle[4];
    s32 i;
    Item *it;

    if ((*(s32 *)(D_8005BF2C + (D_80058DCC * 0x1C0)) == 0) || (D_8011C36C != 0)) {
        for (i = 0, it = D_8011E804.items; i < D_8011E804.count; i++, it++) {
            delta[0] = it->x - *(s32 *)(obj + 0x14);
            delta[1] = it->y - *(s32 *)(obj + 0x18);
            delta[2] = it->z - *(s32 *)(obj + 0x1C);
            angle[0] = *(s16 *)(obj + 0x110);
            angle[1] = *(s16 *)(obj + 0x116);
            angle[2] = *(s16 *)(obj + 0x11C);
            Math_LookAtMatrix(delta, angle, mtx);
            Math_RotateMatrixZ(mtx, mtx, it->rot);
            Model_DrawAt(D_8011E804.model, it, mtx, -3, 0, 0, 0);
        }
    }
}
