#include "common.h"
/** Debrief_DrawMedal @ 0x80084E58 (FRONTEND.OVL) [confirmed]
 * Partly read: if 0x800AAA8C is a loaded model it sets lights/matrix (Math_SetIdentityMatrix,
 * Light_SetColor/Direction, Math_RotateMatrixX/Z) and draws it with Model_DrawAt, rotating it by 10 units per
 * frame; called from Screen_Debrief_Handler.
 */

typedef struct { s32 v[4]; } Vec4;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

extern Vec4 D_800740B4;
extern Vec4 D_800740C4;
extern void *D_800AAA8C;
extern s32 D_80094904;
typedef struct {
    s32 pad00[2];
    s32 x, y, z;
    u8 pad14[0x44];
    MATRIX matrix;
} Camera;

extern Camera D_8005B538;

void Math_SetIdentityMatrix(MATRIX *m);
void Cam_Update(void *cam);
void Light_SetDirection(s32 idx, Vec4 *dir);
void SetBackColor(s32 r, s32 g, s32 b);
void Math_RotateMatrixX(MATRIX *src, MATRIX *dst, s32 angle);
void Math_RotateMatrixZ(MATRIX *src, MATRIX *dst, s32 angle);
void Light_SetColor(s32 idx, s32 r, s32 g, s32 b);
void Model_DrawAt(void *model, Vec4 *pos, MATRIX *m, s32 a, s32 b, s32 c, s32 d);

void Debrief_DrawMedal(void)
{
    MATRIX m;
    Vec4 dir = D_800740B4;
    Vec4 pos = D_800740C4;

    if (D_800AAA8C != 0) {
        Math_SetIdentityMatrix(&D_8005B538.matrix);
        D_8005B538.z = 0;
        D_8005B538.y = 0;
        D_8005B538.x = 0;
        Cam_Update(&D_8005B538);
        Light_SetDirection(0, &dir);
        SetBackColor(0x60, 0x60, 0x60);
        Math_SetIdentityMatrix(&m);
        D_80094904 += 10;
        Math_RotateMatrixX(&m, &m, 0x400);
        Math_RotateMatrixZ(&m, &m, D_80094904);
        Light_SetColor(0, 0x80, 0x80, 0xB4);
        Model_DrawAt(D_800AAA8C, &pos, &m, -2, 1, 0, 1);
    }
}
