/** Script_Cmd_CreateAiGroup @ 0x800A10D8 (GAME.OVL) [confirmed]
 * Command 69 (5 args): AiGroup_Create(arg0 leader, arg1 member composite, arg2, arg3, byte arg4, 0). Real uses:
 * always (obj, comp, 2, 30, 1) for the parasite groups (MISS10, MISS13B); meaning of arg2..4 not verified
 * (stored in +0x74/+0x78/+0x7c). 13 uses/2 files.
 */
#include "common.h"

void AiGroup_Create(s32, s32, s32, s32, u8, s32);
s32 Script_Cmd_CreateAiGroup(void *self, s32 *args) {
    s32 a, b, c, d;
    a = *args;
    args++;
    b = *args;
    args++;
    c = *args;
    args++;
    d = *args;
    AiGroup_Create(a, b, c, d, args[1], 0);
    return 1;
}
