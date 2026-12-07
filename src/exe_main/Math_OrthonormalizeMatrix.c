/** Math_OrthonormalizeMatrix @ 0x80019ACC (SLUS_009.24) [confirmed]
 * disassembled EXE: a2=a0 (3x3 short matrix), forward=Z column (+4,+0xA,+0x10), up=-Y column (+2,+8,+0xE), jal
 * Math_LookAtMatrix(8001edcc) which rewrites the same orthonormal matrix: re-normalises an object's rotation
 * (called from Obj_UpdateAll 80031084).
 */
#include "common.h"

extern void Math_LookAtMatrix(s32 *a, s32 *b, void *c);

void Math_OrthonormalizeMatrix(void *arg0) {
    s32 a[3];
    s32 b[3];
    s16 *m = arg0;

    a[0] = -m[1];
    a[1] = -m[4];
    a[2] = -m[7];
    b[0] = m[2];
    b[1] = m[5];
    b[2] = m[8];
    Math_LookAtMatrix(b, a, arg0);
}
