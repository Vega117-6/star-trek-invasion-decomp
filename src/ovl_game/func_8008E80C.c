#include "common.h"
/** Mission_StartDriftCurrent @ 0x8008E80C (GAME.OVL) [confirmed]
 * From Script_Cmd_SetDriftCurrent (cmd 46) with (object position, direction = Z axis of arg0's orientation, set
 * arg1, strength arg2): creates 80058ce0 once, saves set +0x54, strength +0x58, thrust +0xAC = dir*strength>>12
 * and target point +0x14 = pos + dir*100000>>6. Strength 0 = off.
 */

typedef struct DriftObj {
    u8 pad0[0x14];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad1[0x48 - 0x20];
    void *update;
    u8 pad2[0x54 - 0x4C];
    s32 strength;
    s32 speed;
    u8 pad3[0xAC - 0x5C];
    s32 dirX;
    s32 dirY;
    s32 dirZ;
} DriftObj;

DriftObj *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
void Math_NormalizeVector(s32 *in, s32 *out);
extern DriftObj *D_80058CE0[];
extern void Mission_UpdateDriftCurrent(void);

void Mission_StartDriftCurrent(s32 *origin, s32 *dir, s32 strength, s32 speed) {
    DriftObj *obj;

    if (D_80058CE0[0] != 0) {
        obj = D_80058CE0[0];
    } else {
        obj = Obj_Create(0, 0, 0, 0, 1);
        obj->update = Mission_UpdateDriftCurrent;
        D_80058CE0[0] = obj;
    }
    obj->strength = strength;
    obj->speed = speed;
    Math_NormalizeVector(dir, &obj->dirX);
    obj->dirX = (obj->dirX * speed) >> 12;
    obj->dirY = (obj->dirY * speed) >> 12;
    obj->dirZ = (obj->dirZ * speed) >> 12;
    obj->posX = origin[0] + ((dir[0] * 100000) >> 6);
    obj->posY = origin[1] + ((dir[1] * 100000) >> 6);
    obj->posZ = origin[2] + ((dir[2] * 100000) >> 6);
}
