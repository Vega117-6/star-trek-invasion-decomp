/** Script_Cmd_CancelTimer @ 0x8009F760 (GAME.OVL) [confirmed]
 * Command 2 (1 arg = timer id): frees the slots of 80116140 with +0xa==id and the threads with byte +0x8c==id
 * (+0x10=0, decrements 8011d594). Not about node triggers: it is the complement of command 1. Also called by
 * Script_FireTimer 800970a4 and Cutscene_FastForwardTimers. 86 uses/16 files.
 */
#include "common.h"

typedef struct {
    s32 state;
    s32 pad4;
    s16 pad8;
    u16 id;
    s32 padC;
} TimerSlot;

typedef struct {
    u8 pad0[0x10];
    s32 active;
    u8 pad14[0x78];
    u8 id;
    u8 pad8D[0xB];
} WatchSlot;

extern TimerSlot *D_80116140;
extern WatchSlot *D_80116144;
extern u16 D_8011D592;
extern u8 D_8011D594;

s32 Script_Cmd_CancelTimer(s32 arg0, u16 *arg1) {
    u16 i;
    u16 j;
    u16 limit;
    u16 id;
    TimerSlot *t;
    WatchSlot *w;

    j = 0;
    limit = D_8011D592;
    t = D_80116140;
    id = *arg1;
    for (i = 0; i < limit; t++) {
        if (t->state != -1) {
            if (t->id == id) {
                t->state = -1;
                D_8011D592--;
            }
            i++;
        }
    }
    limit = D_8011D594;
    w = D_80116144;
    for (; j < limit; w++) {
        if (w->active != 0) {
            if (w->id == (u8)id) {
                w->active = 0;
                D_8011D594--;
            }
            j++;
        }
    }
    return 1;
}
