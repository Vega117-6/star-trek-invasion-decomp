/** Cam_UpdateDecayingShake @ 0x800DCAFC (GAME.OVL) [confirmed]
 * Every frame SetGeomOffset(screen center 8005C36A/8005C36E + Math_RandRange(-amp,amp) per axis with
 * amp=+0x54>>8), decrements +0xB8 and reduces +0x54 by +0x58; when timer <0 restores the center, Obj_Destroy and
 * zeroes 0x80058CBC.
 */
#include "common.h"

s32 Math_RandRange(s32, s32);
void SetGeomOffset(s32, s32);
void Obj_Destroy(void *);
extern s16 D_8005C36A[];
extern s16 D_8005C36E;
extern void *D_80058CBC;

void Cam_UpdateDecayingShake(void *obj) {
    s32 amplitude;
    s32 negAmplitude;
    s32 offsetX;
    s32 offsetY;

    amplitude = *(s32 *)((u8 *)obj + 0x54) >> 8;
    negAmplitude = -amplitude;
    offsetX = D_8005C36A[0] + Math_RandRange(negAmplitude, amplitude);
    offsetY = D_8005C36E + Math_RandRange(negAmplitude, amplitude);
    SetGeomOffset(offsetX, offsetY);
    *(s32 *)((u8 *)obj + 0xB8) = *(s32 *)((u8 *)obj + 0xB8) - 1;
    *(s32 *)((u8 *)obj + 0x54) = *(s32 *)((u8 *)obj + 0x54) - *(s32 *)((u8 *)obj + 0x58);
    if (*(s32 *)((u8 *)obj + 0xB8) < 0) {
        SetGeomOffset(D_8005C36A[0], D_8005C36E);
        Obj_Destroy(obj);
        D_80058CBC = 0;
    }
}
