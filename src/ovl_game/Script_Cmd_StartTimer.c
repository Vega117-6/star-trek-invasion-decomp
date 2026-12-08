#include "common.h"
/** Script_Cmd_StartTimer @ 0x8009F67C (GAME.OVL) [confirmed]
 * Command 1 (4 args): arg0 timer id, arg1 function INDEX (table 80116138), arg2 period in seconds*30, arg3 runs
 * (0=infinite); 16-byte slot in 80116140 + Script_FireTimer. Verified on DMISS1 (1,3,1,1 -> STARDATE). 290
 * uses/31 files. game_b_r2.md has arg2/arg3 swapped.
 */

s32 Script_Cmd_CancelTimer(s32, s32 *);
s32 Script_FireTimer(s32 *, s32);
extern s32 *D_80116140;
extern u16 D_8011D592;
s32 Script_Cmd_StartTimer(s32 arg0, s32 *args) {
    s32 sp10; s32 *slot; s32 *cur; s32 value; u16 duration;
    slot=D_80116140; cur=args; sp10=*cur;
    Script_Cmd_CancelTimer(0,&sp10); cur++;
    if (*slot != -1) { do { slot+=4; } while (*slot != -1); }
    D_8011D592+=1; *(s16 *)((u8 *)slot+0xA)=(s16)sp10; *slot=*cur; cur++;
    value=*cur; duration=(u16)value;
    *(u16 *)((u8 *)slot+4)=duration; *(s16 *)((u8 *)slot+8)=duration;
    cur++;
    if (*(u16 *)((u8 *)slot+4)==1) *(s16 *)((u8 *)slot+8)=(s16)(value+1);
*(s16 *)((u8 *)slot+6)=(s16)*cur;
    ((volatile s32 *)slot)[3]=0;
    Script_FireTimer(slot,0); return 1;
}
