#include "common.h"
/** Script_KillDuplicateThread @ 0x800A023C (GAME.OVL) [confirmed]
 * If the current thread has flag 4 (from trigger), searches 80116144 (24 x 0x98) for ANOTHER thread with flag 4,
 * same event code (trigger+0) and same node (Mission_FindTriggerNode), frees it (+0x10=0, 8011d594--) and
 * returns 1. Only caller Script_Cmd_WaitForEvent.
 */

typedef struct Thread { u8 pad0[0x10]; s32 active; u8 pad1[0x7A]; u8 flags; u8 node; u8 pad2[0x08]; } Thread;
typedef struct Trigger { u8 kind; u8 pad[0x2F]; } Trigger;
extern Thread *D_80116144;
extern Trigger *D_8011C2A0;
extern u8 D_8011D594;
s32 Mission_FindTriggerNode(Trigger *t);

s32 Script_KillDuplicateThread(Thread *self) {
    Thread *t = D_80116144;
    Trigger *mine;
    s32 myNode;
    u32 count;
    u16 i;
    Trigger *other;

    if (!(self->flags & 4)) {
        return 0;
    }
    mine = &D_8011C2A0[self->node];
    myNode = Mission_FindTriggerNode(mine);
    count = D_8011D594;
    for (i = 0; i < count; t++) {
        if (t >= D_80116144 + 0x18) {
            return 0;
        }
        if (t->active != 0) {
            if ((t->flags & 4) && t->node != 0xFF) {
                other = &D_8011C2A0[t->node];
                if (t != self && other->kind == mine->kind && Mission_FindTriggerNode(other) == myNode) {
                    t->active = 0;
                    D_8011D594--;
                    return 1;
                }
            }
            i++;
        }
    }
    return 0;
}
