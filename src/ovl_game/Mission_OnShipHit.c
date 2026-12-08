#include "common.h"
/** Mission_OnShipHit @ 0x800AD18C (GAME.OVL) [confirmed]
 * Raises script event 0 (ShotAt) with 5 arguments (attacker, shields %, hull %, victim, weapon) via
 * Script_RaiseEvent 0x8009F1F4 and Script_DispatchEvent 0x80096384; sets +0x104|=0x80 if the attacker is the
 * player. F039 correction: it is not event 5.
 */

s32 Mission_GetShieldDamagePercent(void *);
s32 Mission_GetHullDamagePercent(void *);
s32 Script_RaiseEvent(void *, s32, s32, s32 *, s32);
s32 Script_DispatchEvent(void *, s32, s32, s32 *, s32);
extern void *D_80058C98;

void Mission_OnShipHit(void *arg0, void *arg1, s32 arg2) {
    s32 eventArgs[5];
    void *obj;
    void *owner;

    obj = *(void **)((u8 *)arg0 + 0x1C);
    if ((obj == NULL) || (*(s8 *)((u8 *)obj + 0xC) != 0)) {
        eventArgs[0] = (s32)arg1;
        eventArgs[1] = Mission_GetShieldDamagePercent(arg0);
        eventArgs[2] = Mission_GetHullDamagePercent(arg0);
        eventArgs[3] = (s32)arg0;
        eventArgs[4] = arg2;
        Script_RaiseEvent(*(void **)arg0, 0xFF, 0, eventArgs, 5);
        Script_DispatchEvent(arg0, 0, 5, eventArgs, 0xFF);
        if (arg1 != NULL && *(void **)((u8 *)arg1 + 0x1C) == *(void **)((u8 *)D_80058C98 + 4)) {
            owner = *(void **)((u8 *)arg0 + 0x1C);
            if (owner != NULL) {
                *(s32 *)((u8 *)owner + 0x104) = *(s32 *)((u8 *)owner + 0x104) | 0x80;
            }
        }
    }
}
