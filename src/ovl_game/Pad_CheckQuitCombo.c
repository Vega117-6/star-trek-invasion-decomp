#include "common.h"
/** Pad_CheckQuitCombo @ 0x80071C3C (GAME.OVL) [confirmed]
 * Read: if (pad & 9)==9 (Select+Start: PSX register bits 0 and 3, same mask as MissionSelect_CheckReset)
 * increments a per-player counter and after 60 frames calls Game_QuitSession; otherwise clears it.
 */

extern s32 *D_80058C9C;
extern s16 D_80058E0C;
void Game_QuitSession(s16 *, s16 *);

struct PadQuitState {
    s16 index;
    u8 pad[0x2A6];
    s16 counter[64];
};
extern struct PadQuitState D_80058DCC;

void Pad_CheckQuitCombo(void) {
    if ((*D_80058C9C & 9) == 9) {
        D_80058DCC.counter[D_80058DCC.index] = (s16) (D_80058DCC.counter[D_80058DCC.index] + 1);
        if (D_80058DCC.counter[D_80058DCC.index] >= 0x3C) {
            Game_QuitSession(&D_80058DCC.index, D_80058DCC.counter);
            D_80058E0C = 0;
        }
    } else {
        D_80058DCC.counter[D_80058DCC.index] = 0;
    }
}
