#include "common.h"
/** Script_Cmd_ShowMessage @ 0x800A1344 (GAME.OVL) [confirmed]
 * Command 14 (3 args): Msg_Push(text, arg1 seconds*30 frames, arg2, -1, 0). Queue of 5 messages (80066630..);
 * ignored if the mission is over. arg2 0/1/2 (216/16/2 uses): in DMISS1 'PILOT 1'->0, 'PILOT2'->1, so probably
 * player/screen. 234 uses/33 files.
 */

void Msg_Push(s32, s32, s32, s32, s32);
s32 Script_Cmd_ShowMessage(s32 unused, s32 *args) {
    s32 a;
    s32 b;
    s32 c;
    a = *args;
    args++;
    b = *args;
    c = args[1];
    Msg_Push(a, b * 30, c, -1, 0);
    return 1;
}
