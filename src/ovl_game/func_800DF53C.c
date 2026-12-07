/** Player_UpdateTurretMode @ 0x800DF53C (GAME.OVL) [confirmed]
 * Mode 2 (Typhon turret, set by Mission_SpawnPlayerTurret with TRK 0x2A..0x30): aim angles 8011E11C/8011E120
 * with pad-driven acceleration (Math_ApproachClamped/Zero), primary fire Proj_FireGlowingShot from the model
 * hotspots 8011E14A and secondary Proj_FireHomingMissile (model 8011E14E/E150), sound
 * Snd_SetPitch/SetChannelVolume on channels 8011E1A0/E1A4, camera fixed on the ship's position.
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    s32 prevX, prevY, prevZ;
} Ship;

typedef struct {
    u8 pad0[8];
    s32 x, y, z;
    u8 pad14[0x58 - 0x14];
    MATRIX mat;
} Camera;

typedef struct {
    u8 padA[0xA0];
    s32 shots;
    u8 padA4[0x1C0 - 0xA4];
} PlayerCtl;

typedef struct {
    s32 held;
    s32 unk4;
    s32 pressed;
} PadState;

typedef struct {
    u8 pad0[4];
    u8 rollAssist;
    u8 rollAssist2;
    u8 pitchAssist;
    u8 pitchAssist2;
    u8 pad8[4];
} FlightCfg;

typedef struct {
    u8 pad0[8];
    s32 x, y, z;
    u8 pad14[0x3C - 0x14];
} Part;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    s16 part;
    u8 pad12[2];
} Mount;

typedef struct {
    u8 pad0[0x14];
    Part *parts;
    u8 pad18[0x36 - 0x18];
    s16 mountCount;
    u8 pad38[4];
    Mount *mounts;
    u8 pad40[0x64 - 0x40];
} Model;

typedef struct {
    u8 pad0[8];
    s16 glow[6];
} GlowState;

s32 Math_ApproachZero(s32 v, s32 step);
s32 Math_ApproachClamped(s32 v, s32 target, s32 step);
void Pad_SetVibration(s32 port, s32 a, s32 b, s32 c);
void Snd_SetPitch(s32 voice, s32 a, s16 pitch);
void Snd_SetChannelVolume(s32 voice, s32 a, s32 vol);
void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
void Player_ReadFlightButtons(PlayerCtl *p);
void Fx_CreateAttachedGlowPair(Ship *ship, VECTOR *pos, MATRIX *m, s32 c0, s32 c1, s32 a, s32 b, s32 c);
void Proj_FireGlowingShot(Ship *ship, VECTOR *pos, VECTOR *dir, s32 a, s32 b);
void Proj_FireHomingMissile(VECTOR *pos, s32 target, MATRIX *m);

extern s32 g_FrameCounter;
typedef struct { Camera *p; } CamHolder;
extern CamHolder g_CurrentCamera[];
extern PadState *D_80058C9C;
extern s16 D_80058DCC;
extern s16 D_80058E14;
extern s16 D_8005BD2C;
extern PlayerCtl D_8005BDA8[];
extern FlightCfg D_8005C2E8[];
extern Model D_8005C9B0[];
typedef struct { s32 v; } ColHolder;
extern ColHolder D_80115EE4;
extern s32 D_80118878;
extern s16 D_8011A5C0;
extern s16 D_8011AC10;
extern s16 D_8011AC14;
extern s16 D_8011AC24;
extern s16 D_8011B3FE;
extern s16 D_8011B400;
extern s16 D_8011C36C;
extern s16 D_8011E10C;
extern s16 D_8011E10E;
extern s32 D_8011E110[];
extern s32 D_8011E11C[];
extern s32 D_8011E120;
extern s32 D_8011E124;
extern s32 D_8011E128;
extern s32 D_8011E134;
extern s16 D_8011E14A;
extern s16 D_8011E14E;
extern s16 D_8011E150;
extern s16 D_8011E154;
extern s16 D_8011E156[];
extern s16 D_8011E158;
extern s16 D_8011E15A;
extern s16 D_8011E15C;
extern s16 D_8011E15E;
extern s16 D_8011E160;
extern s16 D_8011E162;
extern s16 D_8011E166;
typedef struct { GlowState **p; } GlowHolder;
extern GlowHolder D_8011E16C;
#define GLOW (D_8011E16C.p)
#define S32(x) (*(s32 *)(x))
#define S16(x) (*(s16 *)(x))
#define CAM (g_CurrentCamera[0].p)
#define CAMA (g_CurrentCamera[0].p)
extern s32 D_8011E170[];
extern s32 D_8011E174[];
extern s32 D_8011E178[];
extern s16 D_8011E17C;
extern s16 D_8011E17E[];
extern s32 D_8011E180;
extern s16 D_8011E184;
extern s16 D_8011E186;
extern s32 D_8011E188;
extern s16 D_8011E18C;
extern s16 D_8011E18E;
extern s32 D_8011E190;
extern s32 D_8011E194;
extern s32 D_8011E198;
extern s32 D_8011E19C[];
extern s32 D_8011E1A0;
extern s32 D_8011E1A4;
extern s32 D_8011E668;

#define ABS(x) ((x) >= 0 ? (x) : -(x))

void Player_UpdateTurretMode(Ship *ship) {
    VECTOR pos;
    VECTOR dir;
    PlayerCtl *ctl;
    FlightCfg *cfg;
    Model *model;
    Mount *mount;
    Part *part;
    Part *part2;
    s32 yawSpeed;
    s32 pitchSpeed;
    s32 yawStep;
    s32 pitchStep;
    s32 scale;
    s32 active;
    s32 i;
    s32 glow;
    s32 vol;
    s16 *g;
    s32 v;
    s32 lim;
    s32 d;
    s32 idx;

    D_8011E124 = D_8011E11C[0];
    D_8011E128 = D_8011E120;
    if (D_8011C36C != 0 || D_80058E14 != 0) {
        Snd_SetChannelVolume(D_8011E1A0, 0, 0);
        Snd_SetChannelVolume(D_8011E1A4, 0, 0);
        return;
    }
    g = &(*GLOW)->glow[0];
    *g = *g * 3 >> 2;
    g = &(*GLOW)->glow[1];
    *g = *g * 3 >> 2;
    ctl = &D_8005BDA8[D_80058DCC];
    if (D_8011E162 > 0) {
        D_8011E162--;
    }
    Player_ReadFlightButtons(ctl);
    yawSpeed = D_8011E180;
    pitchSpeed = D_8011E188;
    yawStep = D_8011E184;
    pitchStep = D_8011E18C;
    cfg = &D_8005C2E8[D_80058DCC];
    if (D_8005BD2C < 6) {
      if (D_8005BD2C >= 3) {
        if (D_8011AC14 == 0) {
            if ((scale = cfg->rollAssist) != 0 && !(D_80058C9C->held & 0x80)) {
                yawSpeed = yawSpeed * scale >> 7;
                yawStep = yawStep * scale >> 7;
            } else if ((scale = cfg->rollAssist2) != 0 && !(D_80058C9C->held & 0x20)) {
                yawSpeed = yawSpeed * scale >> 7;
                yawStep = yawStep * scale >> 7;
            }
        }
        if (D_8011AC10 == 0) {
            if (((scale = cfg->pitchAssist) != 0 && !(D_80058C9C->held & 0x10)) ||
                ((scale = cfg->pitchAssist2) != 0 && !(D_80058C9C->held & 0x40))) {
                pitchSpeed = pitchSpeed * scale >> 7;
                pitchStep = pitchStep * scale >> 7;
            }
        }
      }
    }
    if ((D_80058C9C->pressed & 0x200) && D_8011E190 == 0 && D_8011E198 == 0) {
        D_8011E194 = 10;
    } else if ((D_80058C9C->pressed & 0x100) && D_8011E198 == 0 && D_8011E190 == 0) {
        D_8011E19C[0] = 10;
    }
    if (D_80058C9C->held & 0xC00) {
        yawSpeed = yawSpeed * D_8011E166 >> 8;
    }
    active = 0;
    if (D_8011B3FE != 0) {
        D_8011E170[0] = Math_ApproachClamped(D_8011E170[0], -yawSpeed, -yawStep);
        active = 1;
    }
    if (D_8011A5C0 != 0) {
        D_8011E170[0] = Math_ApproachClamped(D_8011E170[0], yawSpeed, yawStep);
        active = 1;
    }
    if (!active && D_8011E170[0] != 0) {
        D_8011E170[0] = Math_ApproachZero(D_8011E170[0], D_8011E186);
    }
    v = D_8011E174[0];
    yawSpeed = v * v / pitchStep;
    active = 0;
    if (D_8011AC24 != 0 && D_8011E10E < D_8011E110[0] >> 8) {
        active = D_8011E10E << 8;
        d = active - D_8011E110[0];
        if (d < 0) {
            d = D_8011E110[0] - active;
        }
        if (yawSpeed < d) {
            D_8011E174[0] = Math_ApproachClamped(v, -pitchSpeed, -pitchStep);
        } else {
            D_8011E174[0] = v + pitchStep;
            if (D_8011E174[0] > -pitchStep) {
                D_8011E174[0] = -pitchStep;
            }
        }
        active = 1;
    }
    if (D_8011B400 != 0 && D_8011E110[0] >> 8 < D_8011E10C) {
        if (yawSpeed < (D_8011E10C << 8) - D_8011E110[0]) {
            (*(s32 *)((u8 *)&D_8011E16C + 8)) = Math_ApproachClamped((*(s32 *)((u8 *)&D_8011E16C + 8)), pitchSpeed, pitchStep);
        } else {
            (*(s32 *)((u8 *)&D_8011E16C + 8)) -= pitchStep;
            if ((*(s32 *)((u8 *)&D_8011E16C + 8)) < pitchStep) {
                (*(s32 *)((u8 *)&D_8011E16C + 8)) = pitchStep;
            }
        }
        active = 1;
    }
    if (!active && D_8011E174[0] != 0) {
        D_8011E174[0] = Math_ApproachZero(D_8011E174[0], D_8011E18E);
    }
    D_8011E110[0] += D_8011E174[0];
    if (D_8011E194 != 0) {
        D_8011E194--;
        D_8011E190 = Math_ApproachClamped(D_8011E190, 0xA300, 0x2000);
    } else if (D_8011E190 != 0) {
        D_8011E190 = Math_ApproachClamped(D_8011E190, 0, -0x1000);
    }
    if (D_8011E19C[0] != 0) {
        D_8011E19C[0]--;
        D_8011E198 = Math_ApproachClamped(D_8011E198, 0xA300, 0x2000);
    } else if (D_8011E198 != 0) {
        D_8011E198 = Math_ApproachClamped(D_8011E198, 0, -0x1000);
    }
    D_8011E11C[0] = (D_8011E11C[0] + D_8011E170[0]) & 0xFFFFF;
    D_8011E11C[0] += D_8011E190;
    D_8011E11C[0] -= D_8011E198;
    D_8011E120 = (D_8011E120 + D_8011E174[0]) & 0xFFFFF;
    if (g_FrameCounter < 5) {
        return;
    }
    if (D_8011E160 != 0) {
        D_8011E160--;
    } else if (D_80058C9C->held & 0x4000) {
        if (D_8011E154 < g_FrameCounter - D_8011E134) {
            Pad_SetVibration(0, 1, 0x78, 1);
            dir.vx = CAM->mat.m[0][2];
            dir.vy = CAM->mat.m[1][2];
            dir.vz = CAM->mat.m[2][2];
            dir.vx -= (ship->x - ship->prevX) * D_80118878 >> 8;
            dir.vy -= (ship->y - ship->prevY) * D_80118878 >> 8;
            dir.vz -= (ship->z - ship->prevZ) * D_80118878 >> 8;
            model = &D_8005C9B0[D_8011E14A];
            mount = model->mounts;
            for (i = 0; i < model->mountCount; i++) {
                part = model->parts;
                part = &part[mount->part];
                pos.vx = part->x + mount->x;
                pos.vy = part->y + mount->y;
                pos.vz = part->z + mount->z;
                ApplyMatrixLV(&CAM->mat, &pos, &pos);
                pos.vx += ship->x;
                pos.vy += ship->y;
                pos.vz += ship->z;
                Proj_FireGlowingShot(ship, &pos, &dir, 0xC, 0x16);
                ctl->shots++;
                (*GLOW)->glow[0] = 0xFA0;
                (*GLOW)->glow[1] = 0xFA0;
                (*GLOW)->glow[2] = 0xFA0;
                (*GLOW)->glow[3] = 0xFA0;
                (*GLOW)->glow[4] = 0xFA0;
                (*GLOW)->glow[5] = 0xFA0;
                
                mount++;
            }
            D_8011E162 = 6;
            D_8011E134 = g_FrameCounter;
        }
        D_8011E156[0] += D_8011E158;
        if (D_8011E156[0] >= D_8011E15A) {
            D_8011E156[0] = D_8011E15A;
            D_8011E160 = D_8011E15E;
        }
    } else if ((*(s16 *)((u8 *)&D_8011E154 + 2)) != 0) {
        (*(s16 *)((u8 *)&D_8011E154 + 2)) -= D_8011E15C;
        if ((*(s16 *)((u8 *)&D_8011E154 + 2)) <= 0) {
            (*(s16 *)((u8 *)&D_8011E154 + 2)) = 0;
        }
    }
    if (D_80058C9C->pressed & 0x8000) {
        idx = 0;
        if (D_8011E178[0] == 0 && D_8011E17C == 0) {
            idx = D_8011E14E;
            D_8011E17C = 0x78;
        } else if (D_8011E17E[0] == 0) {
            idx = D_8011E150;
            D_8011E17E[0] = 0x78;
        }
        if (idx != 0) {
            model = &D_8005C9B0[idx];
            mount = model->mounts;
            for (i = 0; i < model->mountCount; i++) {
                part2 = model->parts;
                part2 = &part2[mount->part];
                pos.vx = part2->x + mount->x;
                pos.vy = part2->y + mount->y;
                pos.vz = part2->z + mount->z;
                Fx_CreateAttachedGlowPair(ship, &pos, &CAMA->mat, 0x2080FF, 0xFFFFFF, 0x6E, 0x37, 4);
                ApplyMatrixLV(&CAMA->mat, &pos, &pos);
                pos.vx += ship->x;
                pos.vy += ship->y;
                pos.vz += ship->z;
                Proj_FireHomingMissile(&pos, D_8011E668, &CAMA->mat);
                ctl->shots++;
                D_80115EE4.v = 0xA0A0A0;
                
            }
            D_8011E178[0] = (D_8011E178[0] + 1) & 1;
        }
    }
    CAM->x = ship->x;
    CAM->y = ship->y;
    CAM->z = ship->z;
    vol = __builtin_abs(D_8011E170[0] + D_8011E198 + D_8011E190) * 256 / D_8011E180;
    if (vol > 0x100) {
        vol = 0x100;
    }
    vol >>= 2;
    Snd_SetPitch(D_8011E1A0, 0, vol);
    Snd_SetChannelVolume(D_8011E1A0, 0, (vol * 2) & 0xFE);
    vol = __builtin_abs(D_8011E174[0]) * 256 / D_8011E180;
    if (vol > 0x100) {
        vol = 0x100;
    }
    vol >>= 2;
    Snd_SetPitch(D_8011E1A4, 0, vol);
    Snd_SetChannelVolume(D_8011E1A4, 0, (vol * 2) & 0xFE);
}
