/** Script_Cmd_SetStarfield @ 0x800A1F98 (GAME.OVL) [confirmed]
 * Commands 29 (4 args) and 30 (table entry with argc 0, 0 uses): arg0 number of stars (<= 80056be4), arg1 <=0x82
 * (dust depth 80066eec), arg2 and arg3 max/min dust brightness (default 180/140, 8003b148). Stars_ComputeBudget.
 * 32 uses/28 files.
 */
#include "common.h"

void Stars_ComputeBudget(void);
extern u32 D_80056A98;
extern u32 D_80056BE4;
extern u32 D_80066EEC;
extern s16 D_80066F00;
extern s16 D_80066F02;
extern s16 D_80066F08;

s32 Script_Cmd_SetStarfield(s32 unused, u32 *args) {
    u32 count;
    u32 depth;
    u32 lo;
    u32 hi;

    count = *args++;
    depth = *args++;
    lo = args[0];
    hi = args[1];
    if (count > D_80056BE4) {
        count = D_80056BE4;
    }
    if (depth > 0x82) {
        depth = 0x82;
    }
    if (lo > 0xFF) {
        lo = 0xFF;
    }
    if (lo == 0) {
        lo = 1;
    }
    if (lo < hi) {
        hi = lo;
    }
    D_80056A98 = count;
    D_80066EEC = depth;
    D_80066F00 = lo;
    D_80066F02 = hi;
    D_80066F08 = (s16)lo * 2 / 3;
    Stars_ComputeBudget();
    return 1;
}
