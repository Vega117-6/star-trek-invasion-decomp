/** Player_UpdateEvasiveAction @ 0x80115670 (GAME.OVL) [confirmed]
 * Per frame in mode 3: moves camera 0x80058C98+8 along the saved direction, sets roll/pitch (+0xE/+0x10/+0x12)
 * from state 8011ABC8/CA/CC according to buttons (0x80/0x20/0x40/0x10 -> direction 1..4), Proj_BreakHomingLocks
 * at step 0x1E, ends beyond 0x13EB or with button and restores Cam_SaveState and +0x0C=0.
 */
#include "common.h"

#define CAMPOS(i) (*(volatile s32 *)((u8 *)g_CurrentCamera + 8 + (i) * 4))
#define CAMSHIP (*(Ship **)((u8 *)g_CurrentCamera + 4))
#define PADBTN (*(s32 *)((u8 *)D_80058C9C + 8))
typedef struct EvasiveState {
    s32 vel[3];
    s32 pad0C[5];
    s32 distOffset;
    s16 timer;
    u16 savedValue;
    s16 scale;
    s16 speed;
    s16 counter;
    s16 mode;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    s16 frame;
    s16 maxSpeed;
    s16 accel;
} EvasiveState;

typedef struct Ship {
    u8 pad[0x10E];
    s16 f10E;
    u8 pad110[4];
    s16 f114;
    u8 pad116[4];
    s16 f11A;
} Ship;

typedef struct Camera {
    u8 pad0[4];
    Ship *ship;
    s32 pos[3];
} Camera;

typedef struct Pad {
    u8 pad0[8];
    s32 buttons;
} Pad;

typedef struct ShipData {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[4];
    s32 f34;
    s32 f38;
    s32 f3C;
} ShipData;

typedef struct Player {
    ShipData *data;
    u8 pad4[0xA];
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    s32 pos[3];
    u8 pad20[0x142];
    s16 f162;
} Player;

typedef struct Control {
    u8 pad0[0xC];
    s16 fC;
    u8 pad0E[0x32];
    s16 mask;
} Control;

typedef struct Cell {
    s16 active;
    u8 pad2[0x26];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x24];
    u16 f58;
} Cell;

extern void * volatile g_CurrentCamera;
extern void *D_80058C9C;
extern s16 D_80058DCC[];
extern Cell D_8005B470[];
extern s16 D_8005BD2C[];
extern u8 D_8005C2E8[];
extern EvasiveState D_8011AB98[];

s32 Ship_GetCameraDistance(Ship *);
s16 Math_ApproachZero(s16, s16);
void Math_NormalizeVector(s32 *, s32 *);
void Proj_BreakHomingLocks(Player *);
void Cam_SaveState(s16);

void Player_UpdateEvasiveAction(Player *arg0, Control *arg1) {
    s32 dir[3];
    EvasiveState *e;
    ShipData *data;
    s32 done;
    s32 dist;
    s32 limit;
    void *cam;

    e = &D_8011AB98[D_80058DCC[0]];
    CAMPOS(0) += (e->vel[0] * e->scale) >> 12;
    CAMPOS(1) += (e->vel[1] * e->scale) >> 12;
    CAMPOS(2) += (e->vel[2] * e->scale) >> 12;
    data = arg0->data;
    done = 0;
    if (data->f2C <= 0x1F3FF) {
        data->f2C = data->f2C + 0x1600;
    }
    dist = Ship_GetCameraDistance(CAMSHIP) - e->distOffset;
    if (dist > 0 && e->speed < e->maxSpeed) {
        e->speed = e->speed + e->accel;
        if (e->speed > e->maxSpeed) {
            e->speed = e->maxSpeed;
        }
        goto check;
    }
    if (dist < 0 && e->speed > -e->maxSpeed) {
        e->speed = e->speed - e->accel;
        if (e->speed < -e->maxSpeed) {
            e->speed = -e->maxSpeed;
        }
        goto check;
    }
    if (e->speed != 0) {
        e->speed = Math_ApproachZero(e->speed, e->accel);
check:
        if (e->speed != 0) {
            cam = g_CurrentCamera;
            dir[0] = arg0->pos[0] - *(s32 *)((u8 *)cam + 8);
            dir[1] = arg0->pos[1] - *(s32 *)((u8 *)cam + 0xC);
            dir[2] = arg0->pos[2] - *(s32 *)((u8 *)cam + 0x10);
            Math_NormalizeVector(dir, dir);
            CAMPOS(0) += (dir[0] * e->speed) >> 12;
            CAMPOS(1) += (dir[1] * e->speed) >> 12;
            CAMPOS(2) += (dir[2] * e->speed) >> 12;
        }
    }
    arg0->rotX = e->rotX;
    arg0->rotY = e->rotY;
    arg0->rotZ = e->rotZ;
    e->timer = e->timer + 0x2D;
    if (e->timer >= 0x13EC) {
        done = 1;
    }
    if (e->counter != 0) {
        u8 *btn = D_8005C2E8 + D_80058DCC[0] * 12;
        if ((PADBTN & 0x80) || btn[4] != 0) {
            e->mode = 1;
        }
        if ((PADBTN & 0x20) || btn[5] != 0) {
            e->mode = 2;
        }
        if ((PADBTN & 0x40) || btn[7] != 0) {
            e->mode = 3;
        }
        if ((PADBTN & 0x10) || btn[6] != 0) {
            e->mode = 4;
        }
        e->counter = e->counter - 1;
    }
    if (e->frame == 0x1E) {
        Proj_BreakHomingLocks(arg0);
    }
    if (e->mode != 0) {
        e->counter = 0;
        switch (e->mode) {
        case 1:
            e->rotY = e->rotY >> 1;
            if (e->frame < 0xF) {
                if (e->rotX >= -0x31) {
                    e->rotX = e->rotX - 7;
                }
            } else {
                e->rotX = Math_ApproachZero(e->rotX, 3);
                e->maxSpeed = e->maxSpeed + (e->accel >> 2);
                if (e->rotZ < 0x50) {
                    e->rotZ = e->rotZ + 7;
                }
            }
            if (e->frame == 0x47) {
                done = 1;
            }
            break;
        case 2:
            e->rotY = e->rotY >> 1;
            if (e->frame < 0x16) {
                if (e->rotX < 0x41) {
                    e->rotX = e->rotX + 7;
                }
            } else {
                e->rotX = Math_ApproachZero(e->rotX, 3);
                e->maxSpeed = e->maxSpeed + (e->accel >> 2);
                if (e->rotZ < 0x50) {
                    e->rotZ = e->rotZ + 7;
                }
            }
            if (e->frame == 0x4E) {
                done = 1;
            }
            break;
        case 3:
            break;
        case 4:
            if (e->rotY >= -0x40) {
                e->rotY = e->rotY - 7;
            }
            break;
        }
        e->frame = e->frame + 1;
    }
    if ((done != 0 || (PADBTN & arg1->mask))
        && ((PADBTN &= ~arg1->mask, D_8005BD2C[D_80058DCC[0]] != 4) || e->timer >= 0x2EE)) {
        Cell *c;
        arg1->fC = 0;
        Cam_SaveState(D_80058DCC[0]);
        c = &D_8005B470[D_80058DCC[0]];
        c->active = 1;
        *(volatile u16 *)&c->f58 = e->savedValue;
        *(volatile s32 *)&c->f28 = -CAMSHIP->f10E;
        *(volatile s32 *)&c->f2C = -CAMSHIP->f114;
        c->f30 = -CAMSHIP->f11A;
    }
    arg0->rotX = arg0->rotX + (arg0->data->f34 >> 8);
    arg0->rotY = arg0->rotY + (arg0->data->f38 >> 8);
    arg0->rotZ = arg0->rotZ + (arg0->data->f3C >> 8);
    if (arg0->f162 >= 6) {
        arg0->f162 = 5;
    }
}
