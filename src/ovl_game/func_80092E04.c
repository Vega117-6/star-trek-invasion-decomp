/** Fx_StartPeriodicWreckage @ 0x80092E04 (GAME.OVL) [confirmed]
 * Verified: Obj_Create with +0x48=Fx_UpdatePeriodicWreckage, +0x54=param_1 (ship set: +9 count, +0xC base index
 * in list DAT_80115F94), +0x58=param_2 (interval), +0x5C=param_3 (multiplier), +0x60=param_4 (pieces per burst),
 * +0x64=param_2>>1 (first timer), +0x68=param_5, +0x6C=param_6. Never terminated. Called by
 * Script_Cmd_StartPeriodicWreckage (800A4974).
 */
#include "common.h"

extern void *Obj_Create(s32, s32, s32, s32, s32);
extern void Fx_UpdatePeriodicWreckage(void);
typedef struct { u8 pad[0x48]; void *fn; s32 f4c, f50; s32 a0, a1, a2, a3, half, a4, a5; } WObj;
void Fx_StartPeriodicWreckage(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    WObj *obj;

    obj = Obj_Create(0, 0, 0, 0, 1);
    obj->fn = Fx_UpdatePeriodicWreckage;
    obj->a0 = arg0;
    obj->a1 = arg1;
    obj->a2 = arg2;
    obj->a3 = arg3;
    obj->half = arg1 >> 1;
    obj->a4 = arg4;
    obj->a5 = arg5;
}
