/** Movie_Request @ 0x80041D10 (SLUS_009.24) [confirmed]
 * Read: if no movie is active (0x8006978C) and none is queued, writes the id to 0x80056C8C and returns 1. Called
 * from Script_Cmd_PlayMovie and Borg_BeginCorePhase.
 */
#include "common.h"

extern s32 D_8006978C;
s32 D_80056C8C;
s32 Movie_Request(s32 id) {
    if (D_8006978C != 0) {
        return 0;
    }
    if (D_80056C8C != 0) {
        return 0;
    }
    D_80056C8C = id;
    return 1;
}
