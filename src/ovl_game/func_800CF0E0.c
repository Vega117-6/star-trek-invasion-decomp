/** Borg_PlayerImpactFeedback @ 0x800CF0E0 (GAME.OVL) [confirmed]
 * If DAT_80056b99==0: Pad_SetVibration(0,1,min(255,speed*255/(ship type+0x10>>8)),15), stores DAT_800569bc in
 * 80116d98[DAT_80058dcc] and Snd_Play(0x86); called twice by Borg_CollidePlayerShip.
 */
#include "common.h"

s32 Obj_GetSpeed(void *);
s32 Pad_SetVibration(s32, s32, s16, s32);
s32 Snd_Play(s32, s32);

extern u8 D_80056B99;
extern s16 D_80058DCC;
extern s32 D_80116D98[];
extern s32 g_FrameCounter;
extern void *g_PlayerShips;
extern s32 g_ShipTypes;

void Borg_PlayerImpactFeedback(void) {
    s32 var_v1;
    void *temp_s0;
    void *ship;
    void *sub;
    void *info;
    s32 idx;

    if (D_80056B99 == 0) {
        ship = g_PlayerShips;
        sub = *(void **)ship;
        info = *(void **)((u8 *)sub + 0x50);
        idx = *((u8 *)info + 0x1A);
        temp_s0 = (void *)(g_ShipTypes + idx * 0x44);
        var_v1 = (s32)(Obj_GetSpeed(ship) * 0xFF) / (*(s32 *)((u8 *)temp_s0 + 0x10) >> 8);
        if (var_v1 >= 0x100) {
            var_v1 = 0xFF;
        }
        Pad_SetVibration(0, 1, (s16)var_v1, 0xF);
        D_80116D98[D_80058DCC] = g_FrameCounter;
        Snd_Play(0x86, 0xF);
    }
}
