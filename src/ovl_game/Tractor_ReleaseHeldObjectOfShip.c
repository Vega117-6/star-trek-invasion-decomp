#include "common.h"
/** Tractor_ReleaseHeldObjectOfShip @ 0x800E39D4 (GAME.OVL) [confirmed]
 * Called at mission end and when the ship is destroyed (Mission_Complete, Mission_Fail, Player_OnShipDestroyed):
 * computes the final point of the beam of slot 8011E1D0[p] and calls Tractor_Release, which lets go of the held
 * object; not a periodic update.
 */

extern s32 D_80115ED8;
extern u8 D_8011E1D0;
extern u8 D_8005BDA8;
extern s16 D_8005BDC8;
extern s16 D_8005BDCE;
extern s16 D_8005BDD4;

void Tractor_GetEmitterPos(u8 *obj, u8 *table, s32 *pos);
void Tractor_Release(s32 handle, s32 *pos, u8 *obj, s32 force);

void Tractor_ReleaseHeldObjectOfShip(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 pos[3];
    s32 slot;
    s32 offset;
    s32 speed;
    s32 var_a3;
    u8 *obj;
    u8 *held;

    var_a3 = arg3;
    slot = arg0 == D_80115ED8;
    obj = &D_8011E1D0 + slot * 0xC8;
    if (*(s16 *)(obj + 0x5C) != 0) {
        held = *(u8 **)(obj + 0x18);
        if (held != NULL) {
            pos[0] = *(s32 *)(held + 0x14);
            pos[1] = *(s32 *)(*(u8 **)(obj + 0x18) + 0x18);
            pos[2] = *(s32 *)(*(u8 **)(obj + 0x18) + 0x1C);
        } else {
            offset = slot * 0x1C0;
            Tractor_GetEmitterPos(obj, &D_8005BDA8 + offset, pos);
            speed = *(s32 *)(obj + 0x54) * 0x7D0;
            var_a3 = *(s16 *)((u8 *)&D_8005BDC8 + offset) * speed;
            pos[0] += var_a3 >> 12;
            var_a3 = *(s16 *)((u8 *)&D_8005BDCE + offset) * speed;
            pos[1] += var_a3 >> 12;
            var_a3 = *(s16 *)((u8 *)&D_8005BDD4 + offset) * speed;
            pos[2] += var_a3 >> 12;
        }
        Tractor_Release(*(s32 *)obj, pos, obj, var_a3);
    }
}
