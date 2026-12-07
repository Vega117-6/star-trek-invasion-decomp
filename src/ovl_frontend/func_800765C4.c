/** Frontend_SelectStartScreen @ 0x800765C4 (FRONTEND.OVL) [confirmed]
 * Selects the first screen into ctx+0x1C from the mission exit code 0x8005BD10 (1-6 -> 24 debriefing, 9/10 ->
 * 0x8005BD5E, 0xB/0xF -> 22, 7 -> 0) and from 0x8005BD24 (first boot -> 0 or 27); loads the music (0x80041960)
 */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 *src;
    u8 pad14[8];
    s32 value;
    s32 handleB;
    s32 handleA;
} StartScreen;

extern s32 D_8005BD24;
extern s32 D_8005BD10;
extern s32 D_800569B4;
extern s32 D_8005BCF8;
extern s16 D_8005BD5C;
extern s16 D_8005BD5E;
extern u16 D_800937F4;

extern void Game_ResetSession(void);
extern void Cd_Cancel(s32 a);
extern s32 Xa_Play(s32 track, s32 sector, s32 loop, s32 a3, s32 a4);

void Frontend_SelectStartScreen(StartScreen *scr) {
    s32 loop;
    s32 track;
    s32 value;

    if (D_8005BD24 == 0) {
        track = 0x2F;
        loop = 1;
        value = -(*scr->src != -1) & 0x1B;
    } else {
        switch (D_8005BD10) {
        case 11:
            value = 0x16;
            if (D_800569B4 != 0) {
                value = 0x1C;
            }
            track = 0x2F;
            loop = 1;
            break;
        case 15:
            value = 0x16;
            track = 0x2F;
            loop = 1;
            break;
        case 14:
            value = 1;
            track = 0x2F;
            loop = 1;
            break;
        case 1:
        case 2:
        case 3:
            value = 0x18;
            if (D_8005BCF8 == 0xF6) {
                value = 1;
            }
            track = 3;
            loop = 0;
            break;
        case 4:
        case 5:
        case 6:
            value = 0x18;
            if (D_8005BCF8 == 0xF6) {
                value = 1;
            }
            track = 0x63;
            loop = 0;
            break;
        case 8:
            value = 1;
            track = 0x2F;
            loop = 1;
            break;
        case 7:
            Game_ResetSession();
            value = 0;
            D_8005BD5C = 0;
            track = 0x2F;
            loop = 1;
            break;
        case 9:
        case 10:
            value = D_8005BD5E;
            track = 0x2F;
            D_8005BCF8 = 0xD9;
            loop = 1;
            break;
        default:
            value = 0;
        common:
            track = 0x2F;
            loop = 1;
            break;
        }
    }
    Cd_Cancel(0);
    if (track != 0x2F) {
        scr->handleA = Xa_Play(track, D_800937F4, loop, 0, 1);
    }
    scr->handleB = Xa_Play(0x2F, D_800937F4, 1, 0, 1);
    scr->value = value;
}
