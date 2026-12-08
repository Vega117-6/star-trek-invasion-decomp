#include "common.h"
/** Light_SetDirection @ 0x8002A48C (SLUS_009.24) [confirmed]
 * ReadLightMatrix, normalises the vector and writes it to row param_1 of light matrix 0x8005B450, then
 * SetLightMatrix; stores the vector and active flag in the light table 0x8005C490+i*0x18.
 */

typedef struct { s32 x, y, z; } Vec3;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } LMatrix;

extern LMatrix D_8005B450;
extern s16 D_8005C496[];
extern s32 D_8005C498[];
extern s32 D_8005C49C[];
extern s32 D_8005C4A0[];

extern void ReadLightMatrix(void *m);
extern void SetLightMatrix(void *m);
extern void Math_NormalizeVector(Vec3 *in, Vec3 *out);

void Light_SetDirection(s32 index, Vec3 *dir) {
    Vec3 norm;
    s32 i3 = index * 3;

    D_8005C496[i3 * 4] = 1;
    ReadLightMatrix(&D_8005B450);
    Math_NormalizeVector(dir, &norm);
    D_8005B450.m[index][0] = norm.x;
    D_8005B450.m[index][1] = norm.y;
    D_8005B450.m[index][2] = norm.z;
    SetLightMatrix(&D_8005B450);
    D_8005C498[i3 * 2] = dir->x;
    D_8005C49C[i3 * 2] = dir->y;
    D_8005C4A0[i3 * 2] = dir->z;
}
