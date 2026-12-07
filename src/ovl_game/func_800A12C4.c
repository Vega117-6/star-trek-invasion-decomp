/** Script_Cmd_StartCutscene @ 0x800A12C4 (GAME.OVL) [confirmed]
 * Command 13 (5 args): a0 path or camera-object, a1 target (-1->0), a2 seconds, a3 anchor (-1->0, used only with
 * a path), a4 follow (1 mode 2, 0 mode 3). 325 uses in 38 files: 228 fixed cameras, 97 paths.
 */
#include "common.h"

extern s32 Cutscene_Start(s32, s32, s32, s32, s32);

s32 Script_Cmd_StartCutscene(void *ctx, s32 *args) {
    s32 first;
    s32 last;
    s32 mid;
    s32 masked;
    s32 none;
    first = *args++;
    last = args[2];
    mid = args[1];
    none = -1;
    masked = last & -(~last != 0);
    if (*args == none) {
        Cutscene_Start(first, 0, mid, masked, args[3]);
    } else {
        Cutscene_Start(first, *args, mid, masked, args[3]);
    }
    return 1;
}
