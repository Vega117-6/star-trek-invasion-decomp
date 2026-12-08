#include "common.h"
/** Script_Cmd_RestoreCheckpoint @ 0x800A4ED4 (GAME.OVL) [confirmed]
 * 0 args: calls Script_StoreCheckpointIndex (script global variable 7) and resets the mission time 0x800569c0 to
 * the saved value 0x801168ec. 2 uses: MISS1 StartUp, MISS1A MAIN; the script then tests global[7] to skip
 * sections already done.
 */

void Script_StoreCheckpointIndex();
extern s32 D_801168EC, D_800569C0;
s32 Script_Cmd_RestoreCheckpoint(void *self, s32 *args) {
    Script_StoreCheckpointIndex();
    D_800569C0 = D_801168EC;
    return 1;
}
