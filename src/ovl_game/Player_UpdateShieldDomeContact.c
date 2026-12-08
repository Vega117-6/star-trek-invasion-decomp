#include "common.h"
/** Player_UpdateShieldDomeContact @ 0x8006E0D8 (GAME.OVL) [confirmed]
 * Reads player state +0x184 (object with Shield_TestPoint true, written by Collision_UpdateAll) and +0x188
 * (previous): on change triggers Fx_AddScreenFlash(0xd0) and Shield_SpawnHit; while inside Beam_KillByOwner,
 * Player_ApplyDamageTick if class+0x2D, ship event 0x2f if different from 0x8011e544; caller Game_Main, does not
 * handle the camera
 */

typedef struct Inner { u8 pad0[0x27]; u8 f27; } Inner;
typedef struct Ent { u8 pad[0x1A]; u8 kind; } Ent;
typedef struct Hold { struct Obj2 *obj; } Hold;
typedef struct Obj2 { u8 pad0[0x27]; u8 f27; u8 pad1[0x28]; Ent *ent; } Obj2;
typedef struct Slot { Hold *h; u8 pad[0x1BC]; } Slot;
typedef struct Pos { u8 pad[0x14]; s32 pos[3]; } Pos;
typedef struct Tab { u8 pad[0x2D]; u8 f2d; } Tab;
typedef struct Rec { u8 pad[0x40]; } Rec;

extern s16 D_80058DCC[];
extern s16 D_80058DDA;
extern Slot D_8005BF2C[];
extern Slot D_8005BF30[];
extern s32 D_80115EE4[];
extern s16 D_8011C36C;
extern s16 D_8011E164;
extern struct { s32 f0; s32 f4; } *D_80058C98;
extern u8 *D_8011C2FC;
extern Hold *D_8011A164;
extern Hold *D_8011E544;
extern struct Pl { struct { u8 pad[0x50]; void *f50; } *o; u8 pad[0x10]; s32 pos[3]; } *D_80115ED4;
extern struct Pl *D_80115ED8;

void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
void Shield_SpawnHit(void *t, s32 *a, s32 *b);
void Beam_KillByOwner(s32 o);
void Player_ApplyDamageTick(s32 p);
void Mission_PostShipEvent(void *a, s32 b, s32 c, s32 d, s32 e);

void Player_UpdateShieldDomeContact(void)
{
    Hold *cur = D_8005BF2C[D_80058DCC[0]].h;
    if (cur != D_8005BF30[D_80058DCC[0]].h) {
        if (cur != 0 || D_80058DDA == 0) {
            Fx_AddScreenFlash(0xD0, 0xD0, 0xD0);
        }
        D_80115EE4[D_80058DCC[0]] = 0xA0A0A0;
        if (D_8005BF2C[D_80058DCC[0]].h != 0) {
            if (D_80058DCC[0] == 0) {
                Shield_SpawnHit(D_8005BF2C[0].h, D_80115ED4->pos, D_80115ED4->pos);
            } else {
                Shield_SpawnHit(D_8005BF2C[D_80058DCC[0]].h, D_80115ED8->pos, D_80115ED4->pos);
            }
        } else {
            if (D_80058DCC[0] == 0) {
                Shield_SpawnHit(D_8005BF30[0].h, D_80115ED4->pos, D_80115ED4->pos);
            } else {
                Shield_SpawnHit(D_8005BF30[D_80058DCC[0]].h, D_80115ED8->pos, D_80115ED4->pos);
            }
        }
        D_8005BF30[D_80058DCC[0]].h = D_8005BF2C[D_80058DCC[0]].h;
    }
    if (D_8005BF2C[D_80058DCC[0]].h != 0 && D_8011C36C == 0 && D_8011E164 == 0) {
        s16 p;
        Beam_KillByOwner(D_80058C98->f4);
        p = D_80058DCC[0];
        D_8011A164 = D_8005BF2C[p].h;
        {
            Obj2 *o = D_8005BF2C[p].h->obj;
            if (o != 0 && ((Tab *)(D_8011C2FC + o->ent->kind * 0x44))->f2d != 0 && o->f27 == 0) {
                Player_ApplyDamageTick(p);
            }
        }
        if (D_8005BF2C[D_80058DCC[0]].h != D_8011E544) {
            Mission_PostShipEvent(D_80115ED4->o->f50, 0x2F, 0, 0, 0);
        }
    } else {
        D_8011A164 = 0;
    }
}
