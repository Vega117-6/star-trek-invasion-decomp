#include "common.h"
/** MissionSelect_FindNextUnlocked @ 0x8008C378 (FRONTEND.OVL) [confirmed]
 * Distance to the next unlocked mission in 0x8005BD68 (limit 0x1D, 0xD with difficulty 0); beyond that, the Dual
 * Play missions if enough missions are completed (Campaign_CountCompleted/6)
 */

typedef struct MenuState {
    u8 pad0[4];
    s8 dual;
} MenuState;

typedef struct Campaign {
    u8 pad0[4];
    s16 dualPlay;
} Campaign;

s32 Campaign_CountCompleted(void);
s32 MissionSelect_DistanceToDualPlay(void);
extern s32 D_8005BD68;
extern Campaign D_8005BD88;
extern MenuState *D_800AAA28;
extern s32 D_800ABF4C;

s32 MissionSelect_FindNextUnlocked(void) {
    s32 limit;
    s32 n;
    s32 mask;
    s32 cur;
    s32 k;
    s32 t;

    n = 0;
    limit = 0x1D;
    if (D_800AAA28->dual == 0) {
        limit = k = 0xD;
    }
    cur = D_800ABF4C;
    mask = D_8005BD68;
    if (cur < limit) {
        for (limit = 0; limit <= cur; limit++) {
            mask >>= 1;
        }
        while (mask != 0) {
            n++;
            if (mask & 1) {
                break;
            }
            mask >>= 1;
        }
    }
    if (n != 0) {
        return n;
    }
    if (D_800AAA28->dual == 0) {
        return 0;
    }
    if (D_8005BD88.dualPlay != 0) {
        k = 5;
    } else {
        k = Campaign_CountCompleted() / 6;
    }
    t = D_800ABF4C - 0x1D;
    if (k != 0) {
        if (t < k) {
            n++;
            n += MissionSelect_DistanceToDualPlay();
        }
    }
    return n;
}
