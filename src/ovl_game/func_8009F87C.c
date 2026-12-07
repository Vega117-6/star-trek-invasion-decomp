/** Script_Cmd_SetNodeTriggerEnabled @ 0x8009F87C (GAME.OVL) [confirmed]
 * Command 4 (4 args): arg0 node reference (obj/grp/comp), arg1 event code, arg2 enable 0/1, arg3 ordinal among
 * the node's triggers with the same code. Writes +0x14 via Script_SetTriggerEnabled; for codes 5/6 also
 * Script_SetProximityWatchEnabled. 987 uses/36 files. Renamed for convention only.
 */
#include "common.h"

extern s32 Mission_FindNodeRecord(void *);
extern s32 Script_DerefArg(s32, void *);
extern s32 Script_IsNone(u8);
extern s32 Script_SetProximityWatchEnabled(s32, s32, s32, s32);
extern s32 Script_SetTriggerEnabled(void *, s32);
extern void *D_8011C29C;
extern void *D_8011C2A0;
s32 Script_Cmd_SetNodeTriggerEnabled(s32 ctx, s32 *args) {
    u8 *entry;
    u16 idx;
    u8 hits;
    u8 *rec;
    s32 flag;
    s32 kind;
    s32 want;
    s32 ref;
    s32 nodeRef;

    ref = *args;
    args++;
    kind = *args;
    args++;
    flag = *args;
    want = args[1];
    rec = (u8 *)D_8011C29C + ((Script_DerefArg(ref, args) & 0xFFFF) * 8);
    if (rec[1] != 0) {
        hits = 0;
        entry = (u8 *)D_8011C2A0 + (*(u16 *)(rec + 2) * 0x30);
        for (idx = 0; idx < rec[1]; idx++) {
            if (entry[0] == (kind & 0xFF)) {
                if ((Script_IsNone(entry[0x15]) & 0xFF) && (want == hits)) {
                    Script_SetTriggerEnabled(entry, flag & 0xFF);
                    nodeRef = Mission_FindNodeRecord(rec);
                    if ((u32) (kind - 5) < 2) {
                        Script_SetProximityWatchEnabled(nodeRef, kind, want, flag & 0xFF);
                    }
                }
                hits++;
            }
            entry += 0x30;
        }
    }
    return 1;
}
