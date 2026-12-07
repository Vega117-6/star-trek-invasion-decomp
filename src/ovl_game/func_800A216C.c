/** Script_Cmd_IsSideEmpty @ 0x800A216C (GAME.OVL) [confirmed]
 * Command 85 (0 args): Ai_CountShipsOnSide(0) counts live ships with flag +0xfc bit 0x4000 (hostile side, set by
 * SetFaction/SetSide order) and +0x100 bit 0x4000 off; 1 if zero, otherwise 0xFFFF. 4 uses in 3 files
 * (Test_Enemies_Destroyed, Test_For_Success).
 */
#include "common.h"

s32 Ai_CountShipsOnSide(s32);
s32 Script_Cmd_IsSideEmpty(void *self, s32 *args) {
    if ((u8)Ai_CountShipsOnSide(0) == 0) {
        return 1;
    }
    return 0xFFFF;
}
