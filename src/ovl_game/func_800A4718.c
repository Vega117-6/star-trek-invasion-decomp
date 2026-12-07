/** Script_Cmd_KillThread @ 0x800A4718 (GAME.OVL) [confirmed]
 * Cmd: 1 arg: frees the first thread in the pool 0x8011c710 without flag 4 whose tag +0x8f (index of the script
 * function it was started with, see Script_StartThread) equals arg; verified MISS10: KillThread(7) = function 7
 * 'Main'. 44 uses in 24 files.
 */
#include "common.h"

typedef struct TriggerRec {
    s32 active;
    u8 pad0[0x7A];
    u8 flags;
    u8 id;
    u8 pad1[0x18];
} TriggerRec;

extern u8 *D_80116144;
extern u8 D_8011D594;

s32 Script_Cmd_KillThread(void *ctx, s32 *args) {
    s32 wanted;
    s32 count;
    s32 j;
    TriggerRec *rec;
    TriggerRec *end;
    u8 *base;
    s32 wantedId;
    s32 unused[2];

    wanted = *args;
    count = D_8011D594;
    j = 0;
    base = D_80116144;
    if (count > 0) {
        wantedId = wanted & 0xFF;
        rec = (TriggerRec *)(base + 0x10);
        end = (TriggerRec *)(base + 0xE50);
    top:
        if (rec >= end) {
            goto out;
        }
        if (rec->active != 0) {
            if (!(rec->flags & 4) && rec->id == wantedId) {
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
out:
    return 1;
}
