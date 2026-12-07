/** Cam_UpdateShake @ 0x8008E764 (GAME.OVL) [confirmed]
 * Callback: SetGeomOffset(8005c36a+rand(+-amplitude +0x54), 8005c36e+rand) every frame (shakes the screen GTE
 * offset, not the camera), --+0xB8; at <0 restores the center, Obj_Destroy and clears 80058cbc.
 */
#include "common.h"

extern void *D_80058CBC;
extern s16 D_8005C36A[];
extern s16 D_8005C36E;

s32 Math_RandRange(s32, s32);
void Obj_Destroy(void *);
void SetGeomOffset(s32, s32);

void Cam_UpdateShake(void *obj) {
    s32 x;
    s32 left;

    x = D_8005C36A[0] + Math_RandRange(-*(s32 *)((u8 *)obj + 0x54), *(s32 *)((u8 *)obj + 0x54));
    SetGeomOffset(x, D_8005C36E + Math_RandRange(-*(s32 *)((u8 *)obj + 0x54), *(s32 *)((u8 *)obj + 0x54)));
    left = *(s32 *)((u8 *)obj + 0xB8) - 1;
    *(s32 *)((u8 *)obj + 0xB8) = left;
    if (left < 0) {
        SetGeomOffset(D_8005C36A[0], D_8005C36E);
        Obj_Destroy(obj);
        D_80058CBC = NULL;
    }
}
