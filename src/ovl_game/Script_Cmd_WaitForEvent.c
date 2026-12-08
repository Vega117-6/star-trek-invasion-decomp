#include "common.h"
/** Script_Cmd_WaitForEvent @ 0x8009F9E8 (GAME.OVL) [confirmed]
 * Command 5 (0 args), only inside trigger bodies: Script_KillDuplicateThread frees another thread with the same
 * event and node; if it frees one it returns 1 (continues), otherwise sets flag 1 of thread+0x8e and returns 0
 * (suspended until Script_WakeWaitingThread). 9 uses/3 files (MISS1A, MISS9, MISS14A).
 */

extern s32 *D_8011D558;
extern u8 *D_8011D578;
s32 Script_KillDuplicateThread(u8 *);
s32 Script_Cmd_WaitForEvent(void *self, s32 *args) {
    if (Script_KillDuplicateThread(D_8011D578)) {
        return 1;
    }
    D_8011D578[0x8E] |= 1;
    return 0;
}
