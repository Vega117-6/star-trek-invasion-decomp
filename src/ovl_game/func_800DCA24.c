/** Cam_StartDecayingShake @ 0x800DCA24 (GAME.OVL) [confirmed]
 * If 8011C36C==0 creates or reuses the object 0x80058CBC with callback +0x48=Cam_UpdateDecayingShake, +0x54
 * amplitude=param_1<<8, +0xB8 duration=param_2 frames, +0x58 decrement=amplitude/duration; only caller
 * Weapon_FireChargedEnhancedPolaron.
 */
#include "common.h"

void *Obj_Create(s32, s32, s32, s32, s32);
void Cam_UpdateDecayingShake(void *obj);
extern void *D_80058CBC[];
extern s16 D_8011C36C;

typedef struct ShakeObj {
    u8 pad0[0xC];
    s8 active;
    u8 pad0D[0x48 - 0xD];
    void (*update)(void *);
    u8 pad4C[0x54 - 0x4C];
    s32 amount;
    s32 step;
    u8 pad5C[0xB8 - 0x5C];
    s32 duration;
} ShakeObj;

void Cam_StartDecayingShake(s32 arg0, s32 arg1) {
    ShakeObj *obj;
    s32 amt;

    if (D_8011C36C == 0) {
        obj = D_80058CBC[0];
        if (obj == NULL || obj->active == 0) {
            obj = Obj_Create(0, 0, 0, 0, 1);
            D_80058CBC[0] = obj;
        }
        obj->update = Cam_UpdateDecayingShake;
        obj->duration = arg1;
        amt = arg0 << 8;
        obj->amount = amt;
        obj->step = amt / obj->duration;
    }
}
