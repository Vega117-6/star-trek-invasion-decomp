#include "common.h"
/** Script_FireTimer @ 0x800970A4 (GAME.OVL) [confirmed]
 * Timer from the 0x10-byte Script_CmdStartTimer (+0 function in 80116138, +4 seconds, +6 repeats, +0xa id):
 * starts the thread with delay +4*30 frames (thread+0x94) and id in +0x8c. With a1!=0 (re-fire from
 * Script_StepThread) repeats if +6==0 or decrements; at the end Script_CancelTrigger.
 */

void *Script_StartThread(s32, s32, s32, s32, s32, s32);
s32 Script_Cmd_CancelTimer(s32, s32 *);
extern u8 *D_80116138;

void Script_FireTimer(void *arg0, s32 arg1) {
    u8 var_s2;
    s32 var_s1;
    s32 sp18;
    s32 id;
    u8 *entry;
    void *thread;
    u16 count;

    var_s2 = 0;
    id = *(s32 *)arg0;
    var_s1 = arg1;
    if ((id & 0xFFFF) != 0xFFFF) {
        entry = D_80116138 + id * 8;
    } else {
        entry = NULL;
    }
    if (entry != NULL) {
        if (var_s1 & 0xFF) {
            count = *(u16 *)((u8 *)arg0 + 6);
            if (count != 0) {
                count--;
                *(u16 *)((u8 *)arg0 + 6) = count;
                if (count == 0) {
                    goto skip;
                }
            }
            var_s2 = 1;
skip:;
        }
        if (var_s1 & 0xFF) {
            if ((var_s2 & 0xFF) == 0) {
                goto cancel;
            }
        }
        thread = Script_StartThread(*(s32 *)entry, 0, 1, 0, (s32)*(u8 *)arg0, 0);
        if (thread != NULL) {
            *(s32 *)((u8 *)thread + 0x94) = *(u16 *)((u8 *)arg0 + 4) * 0x1E;
            *(s8 *)((u8 *)thread + 0x8C) = (s8)*(u16 *)((u8 *)arg0 + 0xA);
        }
    }
cancel:
    if ((var_s1 & 0xFF) != 0 && (var_s2 & 0xFF) == 0) {
        sp18 = *(u16 *)((u8 *)arg0 + 0xA);
        Script_Cmd_CancelTimer(0, &sp18);
    }
}
