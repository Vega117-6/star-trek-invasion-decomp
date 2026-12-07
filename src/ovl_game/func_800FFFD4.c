/** AiGroup_AllocMemberSlots @ 0x800FFFD4 (GAME.OVL) [confirmed]
 * Searches table 8011FCE8 (40 entries, max index 0x27) for a run of n+1 empty slots and writes the starting
 * index into param_1+0x2A and 0 into +0x2B, i.e. obj+0x7E start and obj+0x7F group count; callers AiGroup_Create
 * and Boss_LaunchParasites.
 */
#include "common.h"

extern s32 D_8011FCE8[];

s32 AiGroup_AllocMemberSlots(void *arg0, s32 arg1) {

    s32 *scan;
    s32 ok;
    u16 cur = 0;
    u16 best = 0xFFFF;

    s32 *table;
    s32 need;
    s32 run;
    s32 probe;
    u32 index;

    do { ok = 1; scan = D_8011FCE8; } while (0);
    need = arg1 + 1;
    table = D_8011FCE8;
loop_1:
    index = cur;
    if (index < 0x28U) {
        if (table[index] != 0) {
            index = (u32)table;
            do {
                cur++;
            } while (((s32 *)index)[cur] != 0);
        }
        index = cur;
        if (index < 0x28U) {
            scan = table;
            run = 0;
            best = cur;
            if (scan[cur] == 0) {
loop_8:
                if ((run & 0xFFFF) < need) {
                    cur += 1;
                    run += 1;
                    if (scan[cur] != 0) {
                        goto block_10;
                    }
                    goto loop_8;
                }
                goto block_11;
            }
block_10:
            if ((run & 0xFFFF) >= need) {
block_11:
                ok = 0;
            }
            if (ok != 0) {
                goto loop_1;
            }
        }
    }
    *((u8 *)arg0 + 0x2A) = best;
    *((u8 *)arg0 + 0x2B) = 0;
    return best & 0xFFFF;
}
