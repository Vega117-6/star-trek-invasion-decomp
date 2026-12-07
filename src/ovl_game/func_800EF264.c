/** Player_ApplyDamageTick @ 0x800EF264 (GAME.OVL) [confirmed]
 * Param = player index: if 80058DCE!=0 or flag 80058E14[i]!=0 flashes (+0xCC..+0xCF, +0x100|=0x100000) and,
 * without cheats 80058DEE/DF0, subtracts 3 from ext+0x38 (shield) then from ext+0x3C (hull) of ship
 * 80115ED4/ED8; at hull 0 calls callback +0x50; callers EnergyBarrier_Update and Cam_UpdateViewTarget.
 */
#include "common.h"

typedef struct PlayerActor {
    u8 unk00[0x38];
    s32 unk38;
    s32 unk3C;
    u8 unk40[0x10];
    void (*unk50)(struct PlayerActor *, s32, struct PlayerActor *);
    u8 unk54[0x78];
    u8 unkCC;
    u8 unkCD;
    u8 unkCE;
    u8 unkCF;
    u8 unkD0[0x30];
    s32 unk100;
} PlayerActor;

extern s16 D_80058DCE[];
extern s16 D_80058DEE;
extern s16 D_80058DF0;
extern s32 g_FrameCounter;
extern PlayerActor *g_PlayerShips;
extern PlayerActor *D_80115ED8;

void Player_ApplyDamageTick(s32 arg0) {
    PlayerActor *obj;
    s32 shade;
    s32 next;

    if (D_80058DCE[0] != 0) return;
    if (D_80058DCE[arg0 + 0x23] != 0) return;
    if (arg0 == 0) {
        obj = g_PlayerShips;
    } else {
        obj = D_80115ED8;
    }
    shade = 0xFF;
    obj->unkCC = shade >> (g_FrameCounter & 1);
    obj->unkCD = shade >> (g_FrameCounter & 1);
    obj->unk100 |= 0x100000;
    shade >>= (g_FrameCounter & 1);
    obj->unkCF = 3;
    obj->unkCE = shade;
    if (D_80058DCE[0x10] != 0) return;
    if (D_80058DCE[0x11] != 0) return;
    if (obj->unk38 != 0) {
        next = 0;
        if (obj->unk38 >= 4) {
            next = obj->unk38 - 3;
        }
        obj->unk38 = next;
    } else {
        s32 n2 = 0;
        if (obj->unk3C >= 4) {
            n2 = obj->unk3C - 3;
        }
        obj->unk3C = n2;
    }
    if (obj->unk3C == 0) {
        obj->unk50(obj, shade, obj);
    }
}
