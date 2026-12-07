/** Msg_Push @ 0x800339D8 (SLUS_009.24) [confirmed]
 * If 0x80058DCE==0 and queue<5: saves duration (0x80066642), tag (0x80066638), param_4 (0x8006664C) per slot and
 * strcpy of the text into 0x80066656+slot*0x50, circular write mod 5. Callers: Script_Cmd_ShowMessage and
 * Player_*.
 */
#include "common.h"

void *strcpy(void *, void *);
extern s16 D_80058DCE;
extern s16 D_80066630[];
extern s16 D_80066634;

void Msg_Push(void *text, s16 arg1, s16 arg2, s16 arg3) {
    s16 next;

    if (D_80058DCE == 0 && D_80066630[0] < 5) {
        *(s16 *)((u8 *)D_80066630 + 0x12 + D_80066634 * 2) = arg1;
        *(s16 *)((u8 *)D_80066630 + 0x8 + D_80066634 * 2) = arg2;
        *(s16 *)((u8 *)D_80066630 + 0x1C + D_80066634 * 2) = arg3;
        strcpy((u8 *)D_80066630 + 0x26 + D_80066634 * 0x50, text);
        next = (u16)D_80066634 + 1;
        D_80066634 = next;
        if (next >= 5) {
            D_80066634 = 0;
        }
        D_80066630[0] = (u16)D_80066630[0] + 1;
    }
}
