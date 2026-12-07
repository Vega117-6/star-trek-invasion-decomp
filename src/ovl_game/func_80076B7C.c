/** Player_UpdateControl @ 0x80076B7C (GAME.OVL) [confirmed]
 * RENAMED: not only targeting. Per player (80058dcc): damps thrust if dead/cinematic, vibration
 * Pad_SetVibration, dispatch on state+0xC (8005bdb4) 0=Player_UpdateFlight 1=Player_UpdateLockMode
 * 2=Player_UpdateSpecialMode 3=Player_UpdateEvasiveAction, then target (L2+R2 event 0x21 or 'NO TARGET
 * AVAILABLE'), Select=Cam_SetViewMode, Player_UpdateWeapons; calls Player_CheckCinematicSkip.
 */
#include "common.h"

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
    s16 mode;
    s16 unkE;
    u8 pad10[0x30];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 pad48[0x10];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    u8 pad64[0xA];
    s16 unk6E;
    u8 pad70[4];
    s16 unk74;
    u8 pad76[2];
    s16 unk78;
    u8 pad7A[4];
    s16 unk7E;
    u8 pad80[0x36];
    s16 unkB6;
    u8 padB8[0x12];
    s16 unkCA;
    s16 unkCC;
    u8 padCE[2];
    s16 unkD0;
    u8 padD2[6];
    s16 unkD8;
    u8 padDA[6];
    s16 unkE0;
    u8 padE2[2];
    s16 unkE4;
    u8 padE6[6];
    s16 unkEC;
    u8 padEE[0x1C0 - 0xEE];
} PlayerCtl;

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x20];
    s32 unk50;
} ShipObj;

typedef struct {
    ShipObj *obj;
    u8 pad4[0x100];
    s32 flags;
} Ship;

typedef struct {
    u8 pad0[4];
    Ship *ship;
    u8 pad8[0x90];
    s16 unk98;
    s16 unk9A;
    u8 pad9C[0xE];
    s16 unkAA;
} Camera;

typedef struct {
    s32 held;
    s32 unk4;
    s32 pressed;
} PadState;

typedef struct {
    u8 pad0[0x18];
    ShipObj **target;
    u8 pad1C[0xC8 - 0x1C];
} TargetSlot;

typedef struct {
    s32 unk0;
    u8 pad4[0x7C];
} LockSlot;

typedef struct {
    u8 pad0[0x678];
    s32 unk678;
} MissionState;

s32 Math_ApproachZero(s32 v, s32 step);
void Pad_SetVibration(s32 port, s32 a, s32 b, s32 c);
void Player_CheckCinematicSkip(void);
void Cam_SetViewMode(Camera *cam, PlayerCtl *p, s32 a, s32 b);
void Player_UpdateFlight(Ship *ship, PlayerCtl *p);
void Player_UpdateWeapons(void);
void Hud_ShowMessage(s32 msg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Mission_PostShipEvent(s32 a, s32 ev, s32 b, s32 c, s32 d);
void Player_UpdateTurretMode(Ship *ship);
void Player_UpdateLockMode(Ship *ship, s32 a, PlayerCtl *p);
void Player_DisableLockMode(s32 idx);
void Player_EnableLockMode(PlayerCtl *p, ShipObj **target);
s32 Reticle_IsTargetInRange(PlayerCtl *p, TargetSlot *slot);
void Reticle_SelectNextTarget(TargetSlot *slot);
void Player_UpdateEvasiveAction(Ship *ship, PlayerCtl *p);

extern s32 D_8004F86C[];
extern Camera *g_CurrentCamera;
extern PadState *D_80058C9C;
extern s16 D_80058DCC;
extern s16 D_80058DCE;
extern s16 D_80058DD2;
extern s16 D_80058DE2[];
extern s16 D_8005BD2C[];
extern s16 D_8005BD54;
extern PlayerCtl D_8005BDA8[];
extern s32 D_80115EEC;
extern MissionState *D_80117144;
extern s32 D_8011B3E8[];
extern s16 D_8011C36C;
extern s16 D_8011DAF6;
extern LockSlot D_8011E398[];
extern TargetSlot D_8011E650[];
extern u8 D_8011FD94;

void Player_UpdateControl(void) {
    Ship *ship;
    PlayerCtl *p;
    ShipObj **target;
    s32 v;
    s16 strength;
    s32 tmp;
    s32 tmp2;
    ShipObj **t;

    ship = g_CurrentCamera->ship;
    p = &D_8005BDA8[D_80058DCC];
    target = D_8011E650[D_80058DCC].target;

    if (D_80058DD2 != 0 || p->unkCA != 0 || D_80058DCE != 0) {
        p->unk58 = Math_ApproachZero(p->unk58, p->unk5A);
        p->unk5C = Math_ApproachZero(p->unk5C, p->unk5E);
        p->unk60 = Math_ApproachZero(p->unk60, p->unk62);
        p->unk6E = Math_ApproachZero(p->unk6E, p->unk74);
        p->unk78 = Math_ApproachZero(p->unk78, p->unk7E);
        ship->obj->unk2C = Math_ApproachZero(ship->obj->unk2C, p->unk8 * 2);
        Player_CheckCinematicSkip();
        return;
    }

    if (D_8005BD2C[D_80058DCC] < 6) {
        if (D_8005BD2C[D_80058DCC] >= 0) {
            if (D_80058C9C->held & p->unk46) {
                D_8011B3E8[D_80058DCC]++;
            } else {
                if (D_8011B3E8[D_80058DCC] != 0) {
                    if (D_8011B3E8[D_80058DCC] < 10 && !(ship->flags & 0x10000)) {
                        Reticle_SelectNextTarget(&D_8011E650[D_80058DCC]);
                    }
                }
                D_8011B3E8[D_80058DCC] = 0;
            }
        }
    }

    if (p->unkCA != 0 || D_8011C36C != 0) {
        Player_CheckCinematicSkip();
        return;
    }

    g_CurrentCamera->unkAA = 0x1000;
    if (p->unkCC != 0) {
        tmp = p->unkD0 * 70;
        tmp2 = p->unkD8;
        Pad_SetVibration(p->unkB6, 1, (s16)(tmp / tmp2), 1);
        g_CurrentCamera->unkAA = (D_80115EEC * p->unkD0 + ((p->unkD8 - p->unkD0) << 12)) / p->unkD8;
    } else if (p->unkE0 != 0) {
        tmp = p->unkE4 * 60;
        tmp2 = p->unkEC;
        Pad_SetVibration(p->unkB6, 1, (s16)(tmp / tmp2), 1);
    }

    switch (p->mode) {
    case 0:
        Player_UpdateFlight(ship, p);
        break;
    case 1:
        Player_UpdateLockMode(ship, D_8011E398[D_80058DCC].unk0, p);
        break;
    case 2:
        Player_UpdateTurretMode(ship);
        return;
    case 3:
        Player_UpdateEvasiveAction(ship, p);
        break;
    }

    if (p->mode != 3) {
        if (D_8011DAF6 == 0 && (D_80058C9C->pressed & 0x300) == 0x300 && !(D_80058C9C->held & 0xC00)
            && (D_80058DE2[1] == 0 || D_80117144->unk678 == 1)) {
            t = D_8011E650[D_80058DCC].target;
            if (t != NULL && *t != NULL) {
                Mission_PostShipEvent(ship->obj->unk50, 0x21, (*t)->unk50, 1, 0);
            } else {
                Hud_ShowMessage(D_8004F86C[0], 0, 1, 0x1E, 0x96, 1, D_80058DCC);
            }
        }
        if ((D_80058C9C->held & 0xF00) == 0xF00) {
            if (g_CurrentCamera->unk9A == 0) {
                Mission_PostShipEvent(ship->obj->unk50, 0x17, 0, 0, 0);
            }
            g_CurrentCamera->unk9A = 1;
        } else {
            *(s16 *)((u8 *)g_CurrentCamera + 0x9A) = 0;
            v = D_8011B3E8[D_80058DCC];
            if (v > 0 && D_8005BD54 != 0) {
                if (p->mode == 1 && v == p->mode) {
                    Player_DisableLockMode(D_80058DCC);
                } else if (D_8011B3E8[D_80058DCC] >= 10) {
                    if (target != NULL && Reticle_IsTargetInRange(p, &D_8011E650[D_80058DCC]) != 0) {
                        Player_EnableLockMode(p, target);
                    }
                }
            }
            if (D_8011FD94 == 0 && (D_80058C9C->pressed & 1) && (p->mode != 1 || D_8005BD54 != 2)
                && !(D_80058C9C->held & 8)) {
                if ((*(Camera *volatile *)&g_CurrentCamera)->unk98 == 0) {
                    if (p->unkE != 0) {
                        Cam_SetViewMode(g_CurrentCamera, p, 0, 0);
                    } else {
                        Cam_SetViewMode(g_CurrentCamera, p, 1, 0);
                    }
                } else {
                    Cam_SetViewMode(g_CurrentCamera, p, 0, 1);
                }
            }
        }
    }

    if (D_8005BD2C[D_80058DCC] == 4) {
        if (*(s32 *)D_80058C9C & 0x600) {
            *(s32 *)D_80058C9C &= ~p->unk40;
            D_80058C9C->pressed &= ~p->unk40;
        }
        if (*(s32 *)D_80058C9C & 0xA00) {
            *(s32 *)D_80058C9C &= ~p->unk42;
            D_80058C9C->pressed &= ~p->unk42;
        }
        if (*(s32 *)D_80058C9C & 0x100) {
            *(s32 *)D_80058C9C &= ~p->unk44;
            D_80058C9C->pressed &= ~p->unk44;
        }
    }
    Player_UpdateWeapons();
}
