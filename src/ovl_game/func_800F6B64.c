/** Pickup_UpdateObject @ 0x800F6B64 (GAME.OVL) [confirmed]
 * Installed in +0x48 by Pickup_Create: +0xE/+0x10/+0x12=0x14, state +0x166 0: Pickup_FindPlayerInRange then
 * entry+0xC effect, Hud_ShowMessage(entry text+8), flash 0x20/0x20/0x80, e7ec--, Ship_StartVanish, +0x166=1,
 * +0xB8=0x5A, Snd_Play; state 1: after 90 frames destructor +0x4C.
 */
#include "common.h"

struct PickupInfo {
    s32 msg;
    void (*onPickup)(void *, void *, s32);
    u8 pad8[2];
    s16 sound;
    u8 padC[8];
};

struct PlayerSlot {
    u8 data[0x1C0];
};

struct Pickup {
    u8 pad0[0xE];
    s16 w0;
    s16 w1;
    s16 w2;
    u8 pad14[0x4C - 0x14];
    void (*onExpire)(void *);
    u8 pad50[4];
    s32 type;
    u8 pad58[0xB8 - 0x58];
    s32 timer;
    u8 padBC[0x166 - 0xBC];
    u8 state;
};

extern struct PickupInfo D_80119570[];
extern struct PlayerSlot D_8005BDA8[];
extern void *D_80115ED4;
extern s32 D_8004F6E8[];
extern u16 D_8011E7EC[];

extern void *Pickup_FindPlayerInRange(void *obj);
extern void Hud_ShowMessage(s32 msg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void Fx_AddScreenFlash(s32 a, s32 b, s32 c);
extern void Ship_StartVanish(void *obj);
extern void Snd_Play(s32 snd, s32 vol);

void Pickup_UpdateObject(struct Pickup *obj) {
    void *player;
    s32 duration;
    void (*fn)(void *, void *, s32);
    s32 other;

    duration = 0xBE;
    obj->w0 = 0x14;
    obj->w1 = 0x14;
    obj->w2 = 0x14;
    switch (obj->state) {
    case 0:
        player = Pickup_FindPlayerInRange(obj);
        if (player != 0) {
            fn = D_80119570[obj->type].onPickup;
            other = player != D_80115ED4;
            fn(player, &D_8005BDA8[other], other);
            other = player != D_80115ED4;
            Hud_ShowMessage(D_8004F6E8[D_80119570[obj->type].msg], 0, 1, 0x1E, duration, 1, other);
            Fx_AddScreenFlash(0x20, 0x20, 0x80);
            D_8011E7EC[0]--;
            Ship_StartVanish(obj);
            obj->state = 1;
            obj->timer = 0x5A;
            Snd_Play(D_80119570[obj->type].sound, 0xF);
        }
        break;
    case 1:
        obj->timer--;
        if (obj->timer <= 0) {
            obj->onExpire(obj);
        }
        break;
    }
}
