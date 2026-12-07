/** Snd_UpdatePlayerEngine @ 0x800CBA0C (GAME.OVL) [confirmed]
 * Read in part: updates the player's engine loop with Snd_SetPitch (Doppler from Math_DotProduct),
 * Snd_SetChannelVolume and Snd_SetVoice3D, then Snd_UpdateDelayedQueue.
 */
#include "common.h"

typedef struct PlayerModel {
    u8 pad0[0x2C];
    s32 speed;
} PlayerModel;

typedef struct PlayerShip {
    PlayerModel *model;
    u8 pad4[0x10];
    s32 x;
    s32 y;
    s32 z;
    s32 prevX;
    s32 prevY;
    s32 prevZ;
    u8 pad2C[0xE4];
    s16 axisX;
    u8 pad112[4];
    s16 axisY;
    u8 pad118[4];
    s16 axisZ;
} PlayerShip;

typedef struct SndCamera {
    s32 pad0;
    PlayerShip *ship;
    s32 x;
    s32 y;
    s32 z;
    s32 pad14;
    s32 x2;
    s32 y2;
    s32 z2;
} SndCamera;

typedef struct EngineSnd {
    s32 base;
    u8 pad4[0xC8];
    s16 flagCC;
    s16 padCE;
    s16 curD0;
    s16 padD2[3];
    s16 maxD8;
    u8 padDA[6];
    s16 flagE0;
    s16 padE2;
    s16 curE4;
    s16 padE6[3];
    s16 maxEC;
    u8 padEE[0x1C0 - 0xEE];
} EngineSnd;

extern SndCamera *g_CurrentCamera;
extern s16 D_80058DCA;
extern s16 D_80058DCC[];
extern s16 D_8005B470;
extern EngineSnd D_8005BDA8[];
extern s32 D_80117038;
extern s16 g_TurretMode;

void Snd_UpdateDelayedQueue(void);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_DotProduct(s32 *a, s32 *b);
void Snd_SetPitch(s32 voice, s32 z, s32 pitch);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
void Snd_SetVoice3D(s32 *pos, s32 voice, s32 vol);
void Snd_SetChannelVolume(s32 chan, s32 z, s32 vol);

#define VOICE(p) (*(s32 *)((u8 *)D_80058DCC + *(p) * 4 - 0x38))
#define CHAN(p) (*(s32 *)((u8 *)D_80058DCC + *(p) * 4 - 0x30))
void Snd_UpdatePlayerEngine(void) {
    s32 v10[4];
    s32 v20[4];
    s32 v30[4];
    s16 *p;
    SndCamera *cam;
    PlayerShip *ship;
    EngineSnd *eng;
    s32 spd;
    s32 pitch;
    s32 vol;
    s32 d;
    s32 idx;
    s32 aspd;
    s32 mode;

    p = D_80058DCC;
    if (*p == 0) {
        Snd_UpdateDelayedQueue();
    }
    if (D_80117038 != 0) {
        D_80117038 = 0;
        return;
    }
    if (D_8005B470 != 0) {
        D_80117038 = 1;
    }
    if (g_TurretMode != 0) {
        return;
    }
    cam = g_CurrentCamera;
    ship = cam->ship;
    idx = *p;
    mode = D_80058DCA;
    eng = &D_8005BDA8[idx];
    aspd = __builtin_abs(ship->model->speed);
    if (mode == 1) {
        spd = aspd >> 8;
        v10[0] = cam->ship->x - cam->x;
        v10[1] = cam->ship->y - cam->y;
        v10[2] = cam->ship->z - cam->z;
        v20[0] = ((spd * cam->ship->axisX) >> 12) - (cam->x - cam->x2);
        v20[1] = ((spd * cam->ship->axisY) >> 12) - (cam->y - cam->y2);
        v20[2] = ((spd * cam->ship->axisZ) >> 12) - (cam->z - cam->z2);
        Math_NormalizeVector(v10, v10);
        pitch = Math_DotProduct(v10, v20) >> 2;
        if (pitch < -500) {
            pitch = -500;
        }
        if (pitch > 500) {
            pitch = 500;
        }
        Snd_SetPitch(VOICE(p), 0, (s16)(0x80 - pitch));
    }
    v30[0] = g_CurrentCamera->ship->x - g_CurrentCamera->ship->prevX;
    v30[1] = g_CurrentCamera->ship->y - g_CurrentCamera->ship->prevY;
    v30[2] = g_CurrentCamera->ship->z - g_CurrentCamera->ship->prevZ;
vol = Math_ApproxDistance3(v30[0], v30[1], v30[2]) * 3000 / (eng->base >> 8) + 1000;
    p = D_80058DCC;
    Snd_SetVoice3D(&g_CurrentCamera->ship->x, VOICE(p), vol >> 1);
    if (eng->flagCC != 0 || eng->flagE0 != 0) {
        if (eng->flagCC != 0) {
            vol = eng->curD0 * 0x6C / eng->maxD8;
        } else {
            vol = eng->curE4 * 0x6C / __builtin_abs(eng->maxEC);
        }
        if (vol > 0x80) {
            vol = 0x80;
        }
        Snd_SetChannelVolume(CHAN(D_80058DCC), 0, vol & 0xFF);
    } else {
        Snd_SetChannelVolume(CHAN(p), 0, 0);
    }
}
