#include "common.h"
/** Obj_StartDrift @ 0x800B4C8C (GAME.OVL) [confirmed]
 * Sole caller Ai_SpawnVentedDebris: update +0x48=800b4d68, normalized direction in +0xac, speed
 * +0x54=param_3<<8, decay +0x58, random rotations +0x60/+0x64/+0x68 with Math_RandRangeSigned and flag +0x94,
 * zeroes +0xa0..+0xa8.
 */

typedef struct DriftObj {
    u8 pad0[0x48];
    void *update;
    u8 pad4C[0x54 - 0x4C];
    s32 speed;
    s32 time;
    u8 pad5C[0x60 - 0x5C];
    s32 spinX;
    s32 spinY;
    s32 spinZ;
    u8 pad6C[0x94 - 0x6C];
    s32 spinning;
    u8 pad98[0xA0 - 0x98];
    s32 angX;
    s32 angY;
    s32 angZ;
    s32 dir;
} DriftObj;

void Math_NormalizeVector(void *src, void *dst);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
void func_800B4D68(void);

void Obj_StartDrift(DriftObj *obj, void *dir, s32 speed, s32 time, s32 lo, s32 hi) {
    obj->update = func_800B4D68;
    Math_NormalizeVector(dir, &obj->dir);
    obj->speed = speed << 8;
    obj->time = time;
    if (lo != 0) goto spin;
    if (hi != 0) {
    spin:
        obj->spinning = 1;
        obj->spinX = Math_RandRangeSigned(lo, hi);
        obj->spinY = Math_RandRangeSigned(lo, hi);
        obj->spinZ = Math_RandRangeSigned(lo, hi);
    } else {
        obj->spinning = 0;
        obj->spinZ = 0;
        obj->spinY = 0;
        obj->spinX = 0;
    }
    obj->angZ = 0;
    obj->angY = 0;
    obj->angX = 0;
}
