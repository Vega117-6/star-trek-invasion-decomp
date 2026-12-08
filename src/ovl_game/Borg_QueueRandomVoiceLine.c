#include "common.h"
/** Borg_QueueRandomVoiceLine @ 0x800D43B0 (GAME.OVL) [confirmed]
 * If DAT_800569bc-80117144+0x684 > 0x2ed picks 0..7 (in state 2 half the time 4), avoids repeating the last one
 * (+0x680) and passes the short from table 0x80118780[2*i] to Voice_Queue: it is a spoken line, not a text
 * message; callers 800d2030 80102198 80104560.
 */

typedef struct BorgVoiceState {
    u8 pad0[0x678];
    s32 field678;
    u8 pad1[4];
    s32 field680;
    s32 field684;
} BorgVoiceState;

extern s32 Math_RandRange(s32 min, s32 max);
extern void Voice_Queue(s16 id);
extern s16 D_80118780[];
extern BorgVoiceState *D_80117144;
extern s32 D_800569BC;

void Borg_QueueRandomVoiceLine(void) {
    s32 line;

    if (D_800569BC - D_80117144->field684 >= 0x2EE) {
        line = Math_RandRange(0, 7);
        if (D_80117144->field678 == 2 && Math_RandRange(0, 1) == 0) {
            line = 4;
        }
        if (line == D_80117144->field680 || (line == 4 && D_80117144->field678 != 2)) {
            line++;
            line = line % 7;
        }
        Voice_Queue(D_80118780[line]);
        D_80117144->field680 = line;
        D_80117144->field684 = D_800569BC;
    }
}
