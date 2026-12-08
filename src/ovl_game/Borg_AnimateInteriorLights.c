#include "common.h"
/** Borg_AnimateInteriorLights @ 0x800D5400 (GAME.OVL) [confirmed]
 * Each call increments the angles 80118790/80118792 (steps 80118794/80118798, &0xfff), rotates (0,0,1000) with
 * Math_EulerToMatrix and sets lights 0 and 1 (Light_SetDirection) with colors (0x28,0x3c,0) and (0x3c,0x28,0).
 */

extern u16 D_80118790[2];
extern s32 D_80118794;
extern s32 D_80118798;

void Math_EulerToMatrix(s16 *Matrix, u16 X, u16 Y, u16 Z);
void ApplyMatrix(s16 *Matrix, s16 *In, s16 *Out);
void Light_SetDirection(s32 Index, s16 *Dir);
void Light_SetColor(s32 Index, s32 R, s32 G, s32 B);

void Borg_AnimateInteriorLights(void) {
    s16 Matrix[16];
    s16 Vec[3];
    s16 Dir[3];
    s32 unused[2];

    D_80118790[0] = (D_80118790[0] + D_80118794) & 0xFFF;
    Math_EulerToMatrix(Matrix, D_80118790[0], 0, 0);
    Vec[0] = 0;
    Vec[1] = 0;
    Vec[2] = 0x3E8;
    ApplyMatrix(Matrix, Vec, Dir);
    Light_SetDirection(0, Dir);
    Light_SetColor(0, 0x28, 0x3C, 0);

    Vec[0] = 0;
    Vec[1] = 0;
    Vec[2] = 0x3E8;
    D_80118790[1] = (D_80118790[1] + D_80118798) & 0xFFF;
    Math_EulerToMatrix(Matrix, 0, D_80118790[1], 0);
    ApplyMatrix(Matrix, Vec, Dir);
    Light_SetDirection(1, Dir);
    Light_SetColor(1, 0x3C, 0x28, 0);
}
