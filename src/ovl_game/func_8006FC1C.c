#include "common.h"
/** Voice_InitIdTable @ 0x8006FC1C (GAME.OVL) [confirmed]
 * Read in part: copies 0x103 shorts from 0x8006C2A0 to 0x80058E1C; the table is read by the script command
 * PlayVoice as Voice_Queue(table[arg]); called by Game_Main.
 */

struct IdTable { s16 v[257]; };
struct VoiceState { s16 count; u8 pad[0x3E]; s16 ids[1]; };
extern struct IdTable D_8006C2A0;
extern struct VoiceState D_80058DDC;

void Voice_InitIdTable(void) {
    struct IdTable table = D_8006C2A0;
    s16 i;

    D_80058DDC.count = 0x103;
    for (i = 0; i < D_80058DDC.count; i++) {
        D_80058DDC.ids[i] = table.v[i];
    }
}
