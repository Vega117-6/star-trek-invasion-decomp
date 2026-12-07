/** EnergyBarrier_SetActive @ 0x800DDBFC (GAME.OVL) [confirmed]
 * Walks Obj_GetListHead(5) (next +0x138) and for barriers with +0x58 or +0x5c == param_1 writes +0x56 =
 * (param_2!=0) and, only if it changes, Fx_AddScreenFlash(200,200,200); only caller
 * Script_Cmd_SetEnergyBarrierActive 800a2140 (command 87).
 */
#include "common.h"

extern s32 Fx_AddScreenFlash(s32, s32, s32);
extern void *Obj_GetListHead(s32);

void EnergyBarrier_SetActive(s32 arg0, s32 arg1) {
    s32 active;
    u8 *obj;

    active = arg1;
    obj = Obj_GetListHead(5);
    if (active != 0) {
        active = 1;
    }
    while (obj != NULL) {
        if ((*(s32 *)(obj + 0x58) == arg0 || *(s32 *)(obj + 0x5C) == arg0) && *(s16 *)(obj + 0x56) != active) {
            *(s16 *)(obj + 0x56) = active;
            Fx_AddScreenFlash(0xC8, 0xC8, 0xC8);
        }
        obj = *(u8 **)(obj + 0x138);
    }
}
