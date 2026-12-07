/** Math_LookAtMatrix @ 0x8001EDCC (SLUS_009.24) [confirmed]
 * normalises the direction and the 'up' vector, derives the axes with two OuterProduct12 and writes the three
 * columns into the 9 shorts of the matrix: orientation matrix from direction + up.
 */
#include "common.h"

extern void Math_NormalizeVector(void *src, void *dst);
extern void OuterProduct12(void *a, void *b, void *out);
extern void VectorNormal(void *src, void *dst);

extern volatile s32 D_8005B698[];
extern volatile s32 D_8005B69C;
extern volatile s32 D_8005B6A0;
extern volatile s32 D_8005B6A8[];
extern volatile s32 D_8005B6AC;
extern volatile s32 D_8005B6B0;
extern volatile s32 D_8005B528[];
extern volatile s32 D_8005B52C;
extern volatile s32 D_8005B530;

void Math_LookAtMatrix(void *eye, void *up, volatile s16 *out) {
    s32 tmp[3];

    Math_NormalizeVector(eye, D_8005B698);
    Math_NormalizeVector(up, tmp);
    OuterProduct12(D_8005B698, tmp, D_8005B6A8);
    VectorNormal(D_8005B6A8, D_8005B6A8);
    OuterProduct12(D_8005B698, D_8005B6A8, D_8005B528);
    VectorNormal(D_8005B528, D_8005B528);
    out[0] = D_8005B6A8[0];
    out[3] = D_8005B6AC;
    out[6] = D_8005B6B0;
    out[1] = D_8005B528[0];
    out[4] = D_8005B52C;
    out[7] = D_8005B530;
    out[2] = D_8005B698[0];
    out[5] = D_8005B69C;
    out[8] = D_8005B6A0;
}
