/** Cam_StartShake @ 0x8008E6C4 (GAME.OVL) [confirmed]
 * If not in cutscene (8011c36c) creates or reuses object 80058cbc with update Cam_UpdateShake (+0x48), amplitude
 * in +0x54 (param_1) and duration in +0xB8 (param_2); called by Asteroid_PlayBumpFeedback, Borg_UpdateSphere,
 * Boss_UpdateEnergyNet, etc.
 */
#include "common.h"

extern s16 D_8011C36C;
extern void *D_80058CBC[];

void *Obj_Create(s32, s32, s32, s32, s32);
void Cam_UpdateShake(void *);

void Cam_StartShake(s32 arg0, s32 arg1) {
    void *obj;

    if (D_8011C36C == 0) {
        obj = D_80058CBC[0];
        if (obj == NULL || *(s8 *)((u8 *)obj + 0xC) == 0) {
            obj = Obj_Create(0, 0, 0, 0, 1);
            D_80058CBC[0] = obj;
        }
        *(void **)((u8 *)obj + 0x48) = (void *)Cam_UpdateShake;
        *(s32 *)((u8 *)obj + 0xB8) = arg1;
        *(s32 *)((u8 *)obj + 0x54) = arg0;
    }
}
