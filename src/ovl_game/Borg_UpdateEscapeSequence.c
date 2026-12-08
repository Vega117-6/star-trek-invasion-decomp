#include "common.h"
/** Borg_UpdateEscapeSequence @ 0x80108A78 (GAME.OVL) [confirmed]
 * Controller created by CoreRemnant: +0xB8 counts frames, +0x5C those with the player on a node >=0; at +0x5C>60
 * white flash, creates front 80108550, starts ambient explosions and destroys 5C8/5CC; with node -1 beyond
 * 330/450 frames damages the player (10000).
 */

typedef struct Vec4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Vec4;

typedef struct EscapeObj {
    u8 pad0[0xD];
    u8 flag;
    u8 pad1[0x14 - 0xE];
    u8 pos[0x48 - 0x14];
    void *update;
    u8 pad2[0x54 - 0x4C];
    s32 f54;
    s32 f58;
    s32 timer;
    s32 f60;
    s32 f64;
    u8 pad3[0xB8 - 0x68];
    s32 frames;
} EscapeObj;

typedef struct PlayerShip {
    u8 pad0[0x14];
    u8 pos[0x38 - 0x14];
    s32 f38;
    s32 f3C;
} PlayerShip;

typedef struct HudState {
    u8 pad[0x598];
    s32 ambient;
    u8 pad2[0x5C8 - 0x59C];
    void *obj0;
    void *obj1;
} HudState;

extern Vec4 D_8006CF38;
extern s16 D_80058DEE[];
extern s16 D_8011DDB2[];
extern s16 D_8011A198;
extern PlayerShip *g_PlayerShips;
extern HudState *D_80117144;
extern u8 Borg_UpdateEscapeBlastWave[];

s32 Fx_AddScreenFlash(s32, s32, s32);
s32 Fx_SpawnWhiteFlash(void *, s32);
EscapeObj *Obj_Create(s32, s32, s32, s32, s32);
s32 Obj_Destroy(void *);
s32 Ship_ApplyDamage(void *, s32, void *, void *, s32, s32, s32);
s32 Snd_StartAmbientExplosions(void);
void Borg_AlignToExitWaypoint(void *);

void Borg_UpdateEscapeSequence(EscapeObj *self) {
    Vec4 vec;
    PlayerShip *ship;
    EscapeObj *o;
    s32 one;

    vec = D_8006CF38;
    self->frames++;
    if (D_8011DDB2[0] == -1 && self->frames >= 0x14B) {
        Fx_AddScreenFlash(7, 0, 0);
        if (self->frames >= 0x1C3) {
            ship = g_PlayerShips;
            ship->f38 = 10;
            ship->f3C = 10;
            if (D_80058DEE[0] != 0) {
                D_80058DEE[0] = 0;
                Ship_ApplyDamage(ship, 0, ship->pos, &vec, 0x2710, 0x2710, 0);
                D_80058DEE[0] = 1;
            } else {
                Ship_ApplyDamage(ship, 0, ship->pos, &vec, 0x2710, 0x2710, 0);
            }
            return;
        }
    } else if (D_8011DDB2[0] >= 0) {
        self->timer++;
    }
    if (self->timer >= 0x3D) {
        Fx_SpawnWhiteFlash(self->pos, 2);
        Obj_Destroy(self);
        one = 1;
        o = Obj_Create(D_8011A198, 0, 0, 0, one);
        o->update = Borg_UpdateEscapeBlastWave;
        o->f58 = 2;
        o->f64 = 0x320;
        o->f54 = one;
        o->timer = 0;
        o->f60 = 0;
        o->flag = 1;
        o->frames = 0;
        Borg_AlignToExitWaypoint(o);
        D_80117144->ambient = Snd_StartAmbientExplosions();
        Obj_Destroy(D_80117144->obj0);
        Obj_Destroy(D_80117144->obj1);
    }
}
