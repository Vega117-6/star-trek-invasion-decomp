#include "common.h"
/** Player_DisableLockMode @ 0x800E4D6C (GAME.OVL) [confirmed]
 * String LOCKMODE OFF via Hud_ShowMessage, Snd_Play(0x85), zeroes lockmode state 8011E3AC and +0x0C (8005BDB4),
 * clears flag 0x10000 from the ship (+0x104), restores speed Obj_GetSpeed<<8 into ext+0x2C and raises script
 * event 0x27 on the target.
 */

typedef struct ObjBody {
    u8 pad0[0x2C];
    s32 speed;
    u8 pad30[0x20];
    s32 owner;
} ObjBody;

typedef struct Obj {
    ObjBody *body;
    u8 pad4[0x100];
    u32 flags;
} Obj;

typedef struct LockLink {
    struct LockLink *next;
    u8 pad4[8];
    s8 valid;
    u8 padD[0x43];
    s32 *script;
} LockLink;

typedef struct PlayerSlot {
    u8 pad0[0x38];
    LockLink *target;
    u8 pad3C[0x10];
    s32 lockState;
    s32 padLock;
    s32 lockValue;
    u8 pad58[0x28];
} PlayerSlot;

typedef struct PlayerRow {
    Obj *obj;
    u8 pad4[0xAC];
} PlayerRow;

typedef struct PlayerBig {
    u8 pad0[0xC];
    s16 lockMode;
    u8 padE[0x1B2];
} PlayerBig;

void Snd_Play(s32 id, s32 vol);
void Hud_ShowMessage(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
s32 Obj_GetSpeed(Obj *o);
void Script_RaiseEvent(s32 a, s32 b, s32 c, s32 *d, s32 e);
void Script_DispatchEvent(s32 *a, s32 b, s32 c, s32 *d, s32 e);

extern PlayerRow D_8005B53C[];
extern PlayerRow D_8005B5D0[];
extern s16 D_8005BD54[];
extern PlayerBig D_8005BDA8[];
extern PlayerSlot D_8011E360[];
extern s32 D_80058CC0[];
extern s32 D_8004F7A8;
extern s32 D_80115F2C;

void Player_DisableLockMode(s32 idx) {
    s32 ev[2];
    Obj *obj;
    PlayerSlot *slot;
    PlayerBig *big;
    LockLink *link;
    s32 *scr;

    obj = D_8005B53C[idx].obj;
    obj->flags &= 0xFFFEFFFF;
    slot = &D_8011E360[idx];
    big = &D_8005BDA8[idx];
    Snd_Play(0x85, 0xF);
    slot->lockState = 0;
    big->lockMode = 0;
    if (D_80058CC0[0] == 0) {
        D_80115F2C = 0;
        Hud_ShowMessage(D_8004F7A8, 0, 1, 0x1E, 0xA0, 1, idx);
    }
    obj->body->speed = Obj_GetSpeed(obj) << 8;
    if (D_8005BD54[0] == 2) {
        *(s16 *)&D_8005B5D0[idx] = slot->lockValue;
    }
    link = slot->target;
    if (link != 0 && link->valid != 0) {
        link = link->next;
        if (link != 0) {
            scr = link->script;
            ev[0] = obj->body->owner;
            ev[1] = (s32)scr;
            Script_RaiseEvent(*scr, 0xFF, 0x27, ev, 2);
            Script_DispatchEvent(scr, 0x27, 2, ev, 0xFF);
        }
    }
}
