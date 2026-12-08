#include "common.h"
/** Script_SetProximityWatchEnabled @ 0x800AD4C0 (GAME.OVL) [confirmed]
 * (node, event type, ordinal, value): finds the ordinal-th pair with object==node and +0xf==type in 0x80058cb0
 * and writes the active flag +0xe; sole caller Script_CmdSetNodeTriggerEnabled (command 4) for triggers 5/6.
 */

typedef struct { s32 id; u8 pad[10]; u8 flag; u8 key; } Rec;
typedef struct { Rec *recs; u8 pad[0x114]; s16 count; } Watch;
extern Watch D_80058CB0;
void Script_SetProximityWatchEnabled(s32 arg0, s32 arg1, s32 arg2, s8 arg3) {
    s32 matches = 0;
    s32 i;
    Rec *rec = D_80058CB0.recs;
    for (i = 0; i < D_80058CB0.count; rec++, i++) {
        if (rec->id == arg0 && rec->key == arg1) {
            if (matches++ == arg2) {
                rec->flag = arg3;
                return;
            }
        }
    }
}
