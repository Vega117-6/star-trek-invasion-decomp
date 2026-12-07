/** Ai_RaiseChasedEvent @ 0x80083C64 (GAME.OVL) [confirmed]
 * Sole caller Ai_UpdateCombat (within 100000 of the target): raises event 0x20 'I'm Being Chased'
 * (docs/missions.md 3.3) with the AI ship and target object records, via Script_RaiseEvent and
 * Script_DispatchEvent (propagates to group/composites). There is no collision.
 */
#include "common.h"

typedef struct ScriptOwner {
    u8 pad0[0x50];
    s32 *script;
} ScriptOwner;

extern s32 Script_RaiseEvent(s32 scriptState, s32 eventId, s32 flags, s32 **eventArgs, s32 argCount);
extern s32 Script_DispatchEvent(s32 *script, s32 eventId, s32 argCount, s32 **eventArgs, s32 flags);

void Ai_RaiseChasedEvent(ScriptOwner **self, ScriptOwner **other) {
    s32 *eventArgs[2];

    eventArgs[0] = (*self)->script;
    eventArgs[1] = (*other)->script;
    Script_RaiseEvent(*(*self)->script, 0xFF, 0x20, eventArgs, 2);
    Script_DispatchEvent((*self)->script, 0x20, 2, eventArgs, 0xFF);
}
