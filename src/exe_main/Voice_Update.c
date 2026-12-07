/** Voice_Update @ 0x800340A4 (SLUS_009.24) [confirmed]
 * Read: if no voice is playing and the queue is not empty (and the CD has no priority requests), extracts the id
 * and plays it with Xa_Play (volume 0x8005BD20); with an empty queue calls Music_Play.
 */
#include "common.h"

s32 Cd_ReadStatus(s32);
void Music_Play(s16);
s32 Xa_Play(s32, u16, s32, s32, s32);
extern void *D_80056C48;
extern u16 D_8005BD20;
extern s32 D_8006661C[];
extern s16 D_80066624;
extern s16 D_80066628;

void Voice_Update(void) {
    s16 nextVoice;

    if (D_8006661C[0] != 0) {
        if (Cd_ReadStatus(D_8006661C[0]) == 2) {
            D_8006661C[0] = 0;
        }
    } else if (*(s16 *)((u8 *)D_8006661C + 4) != 0) {
        if (D_80056C48 == NULL || ((u8 *)D_80056C48)[0xB] == 0) {
            D_8006661C[0] = Xa_Play(*(s32 *)((u8 *)D_8006661C + D_80066624 * 4 - 0x14), D_8005BD20, 0, 1, 0);
            *(s16 *)((u8 *)D_8006661C + 4) = *(s16 *)((u8 *)D_8006661C + 4) - 1;
            nextVoice = D_80066624 + 1;
            D_80066624 = nextVoice;
            if (nextVoice >= 5) {
                D_80066624 = 0;
            }
        }
    } else if (D_80066628 != 0) {
        Music_Play(D_80066628);
        D_80066628 = 0;
    }
}
