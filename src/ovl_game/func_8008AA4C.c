/** Backdrop_UpdateBillboard @ 0x8008AA4C (GAME.OVL) [confirmed]
 * Verified: +0x54 += +0x58 (8-bit fractional angle, +0xE = +0x54>>8); when the integer value changes or +0x70
 * !=0 rebuilds matrix +0x10C with third column = unit vector toward camera (position DAT_80058C98+8..+0x10 minus
 * +0x14..), first column = cross product (OuterProduct12) with vector -(column Y), second column from the second
 * product: object always faces the camera (billboard). Also writes +0x162 = 0x1E. Installed (+0x48) by
 * Mission_SpawnBackdropObject (8008a524 r.55) and Class9 (8008a7fc r.44).
 */
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
} CameraObj;

typedef struct {
    u8 pad0[0xE];
    s16 frame;
    u8 pad10[4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x34];
    s32 anim;
    s32 animSpeed;
    u8 pad5C[0x14];
    s32 dirty;
    u8 pad74[0x98];
    s16 m[3][3];
    u8 pad11E[0x44];
    s16 timer;
} Billboard;

extern CameraObj *D_80058C98[];
extern void Math_NormalizeVector(VECTOR *in, VECTOR *out);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *c);

void Backdrop_UpdateBillboard(Billboard *b)
{
    VECTOR dir;
    VECTOR up;
    VECTOR side;
    s32 old;
    s32 next;

    old = b->anim;
    next = old + b->animSpeed;
    b->timer = 30;
    b->anim = next;
    if (b->dirty != 0 || (old >> 8) != (next >> 8)) {
        b->dirty = 0;
        dir.vx = D_80058C98[0]->x - b->x;
        dir.vy = D_80058C98[0]->y - b->y;
        dir.vz = D_80058C98[0]->z - b->z;
        Math_NormalizeVector(&dir, &dir);
        up.vx = -b->m[0][1];
        up.vy = -b->m[1][1];
        up.vz = -b->m[2][1];
        OuterProduct12(&dir, &up, &side);
        Math_NormalizeVector(&side, &side);
        OuterProduct12(&dir, &side, &up);
        Math_NormalizeVector(&up, &up);
        b->m[0][0] = side.vx;
        b->m[1][0] = side.vy;
        b->m[2][0] = side.vz;
        b->m[0][1] = up.vx;
        b->m[1][1] = up.vy;
        b->m[2][1] = up.vz;
        b->m[0][2] = dir.vx;
        b->m[1][2] = dir.vy;
        b->m[2][2] = dir.vz;
        b->frame = b->anim >> 8;
    }
}
