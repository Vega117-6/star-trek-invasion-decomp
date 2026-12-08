#include "common.h"
/** Script_Cmd_TestObjectFlag @ 0x800A219C (GAME.OVL) [confirmed]
 * Command 33 (2 args): 1 if bit arg1 of the object byte +0x20 is set, otherwise 0xFFFF. Used with arg1=0 (bit 0
 * = destroyed/event fired; 10 uses, Select_Alive_*) and 2 (1 use). 11 uses in 5 files.
 */

s32 Script_Cmd_TestObjectFlag(void *self, s32 *args) {
    if ((((u8 *)args[0])[0x20] >> args[1]) & 1) {
        return 1;
    }
    return 0xFFFF;
}
