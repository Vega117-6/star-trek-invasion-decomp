/** Script_Cmd_KillTriggerThread @ 0x800A47C4 (GAME.OVL) [confirmed]
 * Cmd: 3 args (node, event code, ordinal): finds the trigger as command 4 does, gets the index with
 * Script_GetTriggerIndex and frees the thread with flag 4 (started by trigger) and matching tag +0x8f; always
 * returns 1. 60 uses in 21 files, ordinal 0 x55.
 */
#include "common.h"

typedef struct ThreadSlot {
    u8 key;
    u8 pad0[0x2F];
} ThreadSlot;

typedef struct ThreadRef {
    u8 pad0;
    u8 count;
    u16 slot;
    s32 pad1;
} ThreadRef;

typedef struct TriggerRec {
    s32 active;
    u8 pad0[0x7A];
    u8 flags;
    u8 id;
    u8 pad1[0x18];
} TriggerRec;

extern s32 Script_DerefArg(s32 value, s32 *args);
extern u16 Script_GetTriggerIndex(ThreadSlot *slot, s32 slotIndex, s32 matches, ThreadRef *ref);
extern u8 *D_80116144;
extern ThreadRef *D_8011C29C;
extern ThreadSlot *D_8011C2A0;
extern u8 D_8011D594;

s32 Script_Cmd_KillTriggerThread(void *ctx, s32 *args) {
    s32 value;
    s32 selector;
    s32 wanted;
    ThreadRef *ref;
    ThreadSlot *slot;
    s32 i;
    s32 matches;
    s32 wantedId;
    s32 count;
    s32 j;
    TriggerRec *rec;
    TriggerRec *end;
    u8 *base;
    s32 trig;

    value = *args++;
    selector = args[0];
    wanted = args[1];
    ref = &D_8011C29C[(u16)Script_DerefArg(value, args)];
    if (ref->count != 0) {
        matches = 0;
        slot = &D_8011C2A0[ref->slot];
        for (i = 0; (u16)i < ref->count; i++, slot++) {
            if (slot->key == (u8)selector) {
                if (wanted == (u8)matches++) {
                    trig = (u16)Script_GetTriggerIndex(slot, i, matches, ref);
                    count = D_8011D594;
                    j = 0;
                    base = D_80116144;
                    if (count > 0) {
                        wantedId = trig & 0xFF;
                        rec = (TriggerRec *)(base + 0x10);
                        end = (TriggerRec *)(base + 0xE50);
                    top:
                        if (rec >= end) {
                            goto out;
                        }
                        if (rec->active != 0) {
                            if ((rec->flags & 4) && rec->id == wantedId) {
                                rec->active = 0;
                                D_8011D594--;
                                goto out;
                            }
                            j++;
                        }
                        if (j >= count) {
                            goto out;
                        }
                        rec++;
                        goto top;
                    }
                    break;
                }
            }
        }
    }
out:
    return 1;
}
