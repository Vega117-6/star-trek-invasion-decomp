#include "common.h"
/** DualVessel_DrawModels @ 0x800826C0 (FRONTEND.OVL) [confirmed]
 * Draws the 3D models of the two chosen ships (0x8001B99C with rotated matrix) and the Vessel Selected text
 * (0x8003237C) once the player has confirmed
 */

extern s32 D_8005B538;
extern s32 D_80098528;
extern s32 D_80056964;
extern s32 D_80093D98;
extern s32 D_80093D9C;
void Cam_Update(void *);
void Math_RotateMatrixY(void *, void *, s32);
void Math_OrthonormalizeMatrix(void *);
void Text_Draw(s32, s32, s32);
void Math_SetIdentityMatrix(void *);
void Math_RotateMatrixX(void *, void *, s32);
void MulMatrix0(void *, void *, void *);
void Model_DrawAt(s32, void *, void *, s32, s32, s32, s32);

void DualVessel_DrawModels(u8 *self) {
    s32 m1[8];
    s32 m2[8];
    s32 idx;
    u8 *ent;
    u8 *mat;

    Cam_Update(&D_8005B538);
    idx = *(s32 *)(self + 8);
    if (idx == *(s32 *)(self + 0x10)) {
        ent = self + (idx * 0x34 + 0x18);
        mat = ent + 0x14;
        Math_RotateMatrixY(mat, mat, 0xA);
        Math_OrthonormalizeMatrix(mat);
        if (*(s32 *)self == 1) {
            Text_Draw(D_80098528, 0xD7, 0x49);
            D_80056964 = 0x101010;
        }
        Math_SetIdentityMatrix(m1);
        Math_RotateMatrixX(m1, m1, D_80093D98);
        MulMatrix0(m1, mat, m2);
        Model_DrawAt(*(s32 *)ent, ent + 4, m2, 0, 0, 0, 1);
        D_80056964 = 0;
    }
    idx = *(s32 *)(self + 0xC);
    if (idx == *(s32 *)(self + 0x14)) {
        ent = self + (idx * 0x34 + 0xB4);
        mat = ent + 0x14;
        Math_RotateMatrixY(mat, mat, 0xA);
        Math_OrthonormalizeMatrix(mat);
        if (*(s32 *)(self + 4) == 1) {
            Text_Draw(D_80098528, 0xD7, 0xAC);
            D_80056964 = 0x101010;
        }
        Math_SetIdentityMatrix(m1);
        Math_RotateMatrixX(m1, m1, D_80093D9C);
        MulMatrix0(m1, mat, m2);
        Model_DrawAt(*(s32 *)ent, ent + 4, m2, 0, 0, 0, 1);
        D_80056964 = 0;
    }
}
