/** Script_Cmd_StartReinforcementWatch @ 0x800A2A3C (GAME.OVL) [confirmed]
 * Cmd 49, 6 args: Obj_Create with callback +0x48 Script_UpdateReinforcementTrigger, flags +0x100|0x200; +0x54=a0
 * id, +0x58=a1 set, +0x5C=a2*30 period, +0x60=a3, +0x64=a4 threshold, +0x68=a5 function. 6 uses in 4 DSMs.
 */
#include "common.h"

void *Obj_Create(s32, s32, s32, s32, s32);
extern s32 Script_UpdateReinforcementWatch(void);

s32 Script_Cmd_StartReinforcementWatch(s32 arg0, s32 *args) {
    s32 field0;
    s32 field1;
    s32 count;
    s32 field3;
    s32 field4;
    s32 field5;
    u8 *obj;

    field0 = *args;
    args++;
    field1 = *args;
    args++;
    count = *args;
    args++;
    field3 = *args;
    args++;
    field4 = *args;
    field5 = args[1];
    obj = Obj_Create(0, 0, 0, 0, 1);
    *(s32 *)(obj + 0x5C) = count * 0x1E;
    *(void **)(obj + 0x48) = (void *)Script_UpdateReinforcementWatch;
    *(s32 *)(obj + 0x100) |= 0x200;
    *(s32 *)(obj + 0x54) = field0;
    *(s32 *)(obj + 0x58) = field1;
    *(s32 *)(obj + 0x60) = field3;
    *(s32 *)(obj + 0x64) = field4;
    *(s32 *)(obj + 0x68) = field5;
    *(s32 *)(obj + 0x6C) = *(s32 *)(obj + 0x5C);
    return 1;
}
