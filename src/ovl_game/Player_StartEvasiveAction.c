#include "common.h"
/** Player_StartEvasiveAction @ 0x8011533C (GAME.OVL) [confirmed]
 * String 'EVASIVE ACTION' via Msg_Push, Weapon_StopFiring, player mode +0x0C=3, Cam_SaveState and camera
 * anchored at ship+(2000,1000,-4500) (state 8011AB98 stride 0x3C, camera 8005B470 mode 3), then
 * Player_UpdateEvasiveAction; called by Player_UpdateFlight.
 */

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct { u8 b[0x3C]; } EvasiveA;
typedef struct { u8 b[0x5C]; } EvasiveB;

extern s16 D_80058DCC[];
extern EvasiveB D_8005B470[];
extern EvasiveA D_8011AB98[];
extern u8 * volatile g_CurrentCamera;
extern s32 D_8004F8CC;

void Weapon_StopFiring(s16);
void Cam_SaveState(s16);
void ApplyMatrixLV(void *, void *, void *);
void VectorNormal(void *, void *);
s32 Ship_GetCameraDistance(void *);
void Player_UpdateEvasiveAction(void *, void *);
void Msg_Push(s32, s32, s16, s32, s32);

#define SHIP F(g_CurrentCamera, u8 *, 4)

void Player_StartEvasiveAction(s16 *arg0) {
    u8 *a;
    u8 *b;
    u16 ang;

    Weapon_StopFiring(D_80058DCC[0]);
    arg0[6] = 3;
    a = (u8 *)&D_8011AB98[D_80058DCC[0]];
    F(a, s16, 0x24) = 0;
    ang = F(g_CurrentCamera, u16, 0x98);
    F(a, s32, 0x10) = 0x7D0;
    F(a, s32, 0x14) = 0x3E8;
    F(a, s32, 0x18) = -0x1194;
    F(a, u16, 0x26) = ang;
    Cam_SaveState(D_80058DCC[0]);
    b = (u8 *)&D_8005B470[D_80058DCC[0]];
    F(b, s16, 0) = 1;
    F(b, s16, 0x58) = 3;
    F(b, s32, 0x28) = -F(SHIP, s16, 0x10E);
    F(b, s32, 0x2C) = -F(SHIP, s16, 0x114);
    F(b, s32, 0x30) = -F(SHIP, s16, 0x11A);
    ApplyMatrixLV(SHIP + 0x10C, a + 0x10, b + 8);
    F(b, s32, 8) += F(SHIP, s32, 0x14);
    F(b, s32, 0xC) += F(SHIP, s32, 0x18);
    F(b, s32, 0x10) += F(SHIP, s32, 0x1C);
    F(a, s32, 0) = F(SHIP, s16, 0x110);
    F(a, s32, 4) = F(SHIP, s16, 0x116);
    F(a, s32, 8) = F(SHIP, s16, 0x11C);
    VectorNormal(a, a);
    F(a, s16, 0x28) = 0xC8;
    F(a, s16, 0x2A) = 0;
    F(a, s32, 0x20) = Ship_GetCameraDistance(SHIP);
    F(a, s16, 0x2C) = 0xF;
    F(a, s16, 0x32) = 0x2D;
    F(a, s16, 0x2E) = 0;
    F(a, s16, 0x30) = 0;
    F(a, s16, 0x34) = 0;
    F(a, s16, 0x36) = 0;
    F(a, s16, 0x38) = 0xC8;
    F(a, s16, 0x3A) = 0x14;
    Player_UpdateEvasiveAction(SHIP, arg0);
    F(F(SHIP, u8 *, 0), s32, 0x34) = 0;
    F(F(SHIP, u8 *, 0), s32, 0x38) = 0;
    F(F(SHIP, u8 *, 0), s32, 0x3C) = 0;
    Msg_Push(D_8004F8CC, 0x3C, D_80058DCC[0], -1, 0);
}
