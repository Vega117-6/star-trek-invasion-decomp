/** Script_ScanNodeTriggers @ 0x8009F238 (GAME.OVL) [confirmed]
 * For the node, scans the triggers (section 6, step 0x30, from 8011c2a0+idx*0x30): active +0x14, code +0 ==
 * event, key +0x15 == param_2; checks the arguments with Script_CheckEventParam, wakes a waiting thread or
 * starts the body (+2) with Script_StartThread; mode +1: 0 once, 2 N times (+0x19).
 */
#include "common.h"

typedef struct EventParam {
    u16 value;
    u16 pad;
} EventParam;

typedef struct Trigger {
    u8 arg2;
    u8 mode;
    u16 target;
    u8 pad4[0x10];
    u8 active;
    u8 arg1;
    u8 startArg;
    u8 pad17[2];
    u8 counter;
    u8 pad1A[2];
    EventParam params[5];
} Trigger;

typedef struct Slot {
    u8 pad0[5];
    u8 used;
    u8 pad6[2];
} Slot;

typedef struct Handler {
    u8 pad0[4];
    Slot *slots;
    u8 slotIndex;
    u8 kind;
    u8 pad[0xE];
} Handler;

typedef struct GroupInfo {
    u8 pad0;
    u8 count;
    u16 first;
    u8 pad4[4];
} GroupInfo;

extern Handler *D_80115FA4;
extern u8 *D_8011614C;
extern GroupInfo *D_8011C29C;
extern Trigger *D_8011C2A0;
extern Trigger *D_8011D560;
extern u16 *D_8011C2B0;
extern u8 D_8011C2D4;

void *memcpy(void *dst, void *src, s32 n);
u8 *Script_AllocThread(void);
u8 Script_CheckEventParam(Slot *slot, EventParam *param, s32 arg, Trigger *trigger);
u8 Script_WakeWaitingThread(Trigger *trigger);
u8 Script_GetTriggerIndex(void);
void Script_StartThread(u16 *target, u8 *thread, u8 startArg, s32 a, s32 index, s32 b);

void Script_ScanNodeTriggers(u16 id, u8 arg1, u8 arg2, s32 *args, u16 argc) {
    Handler *handler;
    GroupInfo *group;
    EventParam *param;
    Slot *slot;
    u8 *thread;
    u16 i;
    u16 j;
    s32 none;
    s32 hasArgs;
    u32 n;
    u8 ok;
    Trigger *trig;

    handler = &D_80115FA4[arg2];
    if (handler->slotIndex != 0xFF) {
        memcpy(D_8011614C + id * 40 + handler->slotIndex * 20, args, argc * 4);
    }
    group = &D_8011C29C[id];
    if (group->count != 0) {
        D_8011D560 = &D_8011C2A0[group->first];
        i = 0;
        if (group->count != 0) {
            none = 0xFFFF;
            n = argc;
            hasArgs = n != 0;
            do {
                trig = D_8011D560;
                if (trig->active != 0 && D_8011D560->arg2 == arg2 && D_8011D560->arg1 == arg1) {
                    if (D_8011C2D4 == 0) {
                        if (handler->kind != D_8011D560->mode) {
                            goto next;
                        }
                    }
                    if (D_8011D560->target == none) {
                        goto next;
                    }
                    ok = 1;
                    thread = Script_AllocThread();
                    memcpy(thread + 0x18, args, n * 4);
                    slot = handler->slots;
                    param = D_8011D560->params;
                    j = 0;
                    if (hasArgs) {
                        do {
                            if (param->value != none && slot->used != 0) {
                                if (Script_CheckEventParam(slot, param, args[j], D_8011D560) == 0) {
                                    ok = 0;
                                    break;
                                }
                            }
                            j++;
                            slot++;
                            param++;
                        } while (j < n);
                    }
                    if (ok == 0) {
                        goto next;
                    }
                    trig = D_8011D560;
                    if (Script_WakeWaitingThread(trig) == 0) {
                        trig = D_8011D560;
                        if (trig->target != none) {
                            Script_StartThread(D_8011C2B0 + D_8011D560->target, thread, D_8011D560->startArg, 0, Script_GetTriggerIndex(), 1);
                        }
                    }
                    if (D_8011D560->mode == 0) {
                        D_8011D560->active = 0;
                    } else if (D_8011D560->mode == 2) {
                        if (D_8011D560->counter == 0 || --D_8011D560->counter == 0) {
                            D_8011D560->active = 0;
                        }
                    }
                }
next:
                D_8011D560++;
                i++;
            } while (i < group->count);
        }
    }
}
