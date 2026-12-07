/** Math_RotateMatrixYXZ @ 0x8001C738 (SLUS_009.24) [confirmed]
 * applies in sequence Math_RotateMatrixY(-a), Math_RotateMatrixX(b), Math_RotateMatrixZ(-c), skipping zero
 * angles, and rewrites the matrix.
 */
#include "common.h"

typedef struct Mat { s16 m[16]; } Mat;

void Math_RotateMatrixX(Mat *src, Mat *dst, s32 angle);
void Math_RotateMatrixY(Mat *src, Mat *dst, s32 angle);
void Math_RotateMatrixZ(Mat *src, Mat *dst, s32 angle);
void Math_CopyMatrixRot(Mat *src, Mat *dst);

void Math_RotateMatrixYXZ(Mat *m, s32 y, s32 x, s32 z) {
    Mat t1;
    Mat t2;

    if (y != 0) {
        if (x != 0) {
            if (z != 0) {
                Math_RotateMatrixY(m, &t1, -y);
                Math_RotateMatrixX(&t1, &t2, x);
                Math_RotateMatrixZ(&t2, m, -z);
            } else {
                Math_RotateMatrixY(m, &t1, -y);
                Math_RotateMatrixX(&t1, m, x);
            }
        } else {
            if (z != 0) {
                Math_RotateMatrixY(m, &t1, -y);
                Math_RotateMatrixZ(&t1, m, -z);
            } else {
                Math_RotateMatrixY(m, &t1, -y);
                Math_CopyMatrixRot(&t1, m);
            }
        }
    } else {
        if (x != 0) {
            if (z != 0) {
                Math_RotateMatrixX(m, &t1, x);
                Math_RotateMatrixZ(&t1, m, -z);
            } else {
                Math_RotateMatrixX(m, &t1, x);
                Math_CopyMatrixRot(&t1, m);
            }
        } else if (z != 0) {
            Math_RotateMatrixZ(m, &t1, -z);
            Math_CopyMatrixRot(&t1, m);
        }
    }
}
