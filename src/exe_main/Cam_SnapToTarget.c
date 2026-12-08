#include "common.h"
/** Cam_SnapToTarget @ 0x8001EFDC (SLUS_009.24) [confirmed]
 * if target (+0): pos = obj+0x14 + Obj_GetCameraOffset; up (cam+0x48) = -(Y axis of the obj matrix,
 * +0x10E,+0x114,+0x11A).
 */

typedef struct Obj {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0xEE];
    s16 rotX;
    u8 pad2[4];
    s16 rotY;
    u8 pad3[4];
    s16 rotZ;
} Obj;
typedef struct Cam {
    Obj *target;
    u8 pad[4];
    s32 x, y, z;
    u8 pad2[0x34];
    s32 rx, ry, rz;
} Cam;
void Obj_GetCameraOffset(Obj *o, s32 *out);
void Cam_SnapToTarget(Cam *cam) {
    s32 off[3];
    if (cam->target != 0) {
        Obj_GetCameraOffset(cam->target, off);
        cam->x = cam->target->x + off[0];
        cam->y = cam->target->y + off[1];
        cam->z = cam->target->z + off[2];
        cam->rx = -cam->target->rotX;
        cam->ry = -cam->target->rotY;
        cam->rz = -cam->target->rotZ;
    }
}
