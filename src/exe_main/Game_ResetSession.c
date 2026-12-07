/** Game_ResetSession @ 0x80029590 (SLUS_009.24) [confirmed]
 * for the 2 players (stride 0x1C0) sets to 1 the flags 0x80058E08+i*2 and 0x8005BDB6+i*0x1C0; 0x8005BD10=0xD
 * (exit code), 0x8005BCF8=0xD9 (mission id), clears 0x8005BCF0/BCEC/BCE8, BD00, etc., 0x8005BD68=9, 0x8005BDA4=7
 * and Game_ResetSessionFlags; called from Game_InitSettings, Game_QuitSession, Frontend_SelectStartScreen,
 * MissionSelect_CheckReset.
 */
#include "common.h"

extern void Game_ResetSessionFlags(void);
extern s16 D_80058E08;
extern s32 D_8005BCE8;
extern s32 D_8005BCEC;
extern s32 D_8005BCF0;
extern s32 D_8005BCF8;
extern s32 D_8005BCFC;
extern s32 D_8005BD00;
extern s32 D_8005BD10;
extern s32 D_8005BD14;
extern s16 D_8005BD60;
extern s16 D_8005BD62;
extern s32 D_8005BD68;
extern s32 D_8005BD6C;
extern s32 D_8005BD70;
extern s32 D_8005BD74;
extern s32 D_8005BD78;
extern s32 D_8005BD7C;
extern s32 D_8005BD84;
extern s32 D_8005BD88;
extern s16 D_8005BDA4;
extern s8 D_8005BDB6[];

void Game_ResetSession(void) {
    s16 *flag;
    s32 off;
    s32 i;
    s16 one;

    i = 0;
    one = 1;
    off = 0;
    flag = &D_80058E08;
    do {
        *flag = one;
        *(s16 *)(D_8005BDB6 + off) = one;
        off += 0x1C0;
        i += 1;
        flag += 1;
    } while (i < 2);
    D_8005BD10 = 0xD;
    D_8005BCF8 = 0xD9;
    D_8005BD68 = 9;
    D_8005BCF0 = 0;
    D_8005BCEC = 0;
    D_8005BCE8 = 0;
    D_8005BD88 = 0;
    D_8005BD84 = 0;
    D_8005BCFC = 0;
    D_8005BD00 = 0;
    D_8005BD6C = 0;
    D_8005BD70 = 0;
    D_8005BD7C = 0;
    D_8005BD74 = 0;
    D_8005BD78 = 0;
    D_8005BD14 = 0;
    D_8005BD60 = 0;
    D_8005BD62 = 0;
    D_8005BDA4 = 7;
    Game_ResetSessionFlags();
}
