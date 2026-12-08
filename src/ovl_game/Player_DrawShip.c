#include "common.h"
/** Player_DrawShip @ 0x8007B5D8 (GAME.OVL) [confirmed]
 * Draw callback (obj+0x40) of the player ship: chooses state from obj+0xFC bit 0x20000 (P1 8005bda8) or
 * otherwise P2 8005bf68, rotates a copy of matrix +0x10c with ext+0x34/+0x38/+0x3c>>8 and the aesthetic angles
 * state+0x58/+0x5c/+0x60, draws the cockpit object state+0x18 in first person, Obj_DrawModel, saves matrix in
 * state+0x1c; pulse color from ext+0x154/+0x156/+0x158.
 */

typedef struct Matrix { s16 m[3][3]; s32 t[3]; } Matrix;

typedef struct ShipData {
    u8 pad00[0x34];
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    u8 pad40[0x154 - 0x40];
    s16 doorOpen;
    s16 doorPos;
    s16 doorDir;
} ShipData;

typedef struct Obj {
    ShipData *data;
    u8 pad04[0x14 - 4];
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad2C[0xFC - 0x2C];
    s32 flags;
    s32 flags100;
    s32 flags104;
    u8 pad108[4];
    Matrix mat;
    u8 pad12C[0x158 - 0x12C];
    s16 x158;
    u8 pad15A[2];
    s16 x15C;
} Obj;

typedef struct PlayerData {
    u8 pad00[0xE];
    s16 xE;
    u8 pad10[6];
    s16 x16;
    Obj *shadow;
    Matrix mat;
    u8 pad3C[0x58 - 0x3C];
    s16 rotX;
    u8 pad5A[2];
    s16 rotY;
    u8 pad5E[2];
    s16 rotZ;
    u8 pad62[0xB6 - 0x62];
    s16 index;
    u8 padB8[0x130 - 0xB8];
    s32 glow;
    s32 glowColor;
    s32 glowSize;
    s32 color;
    u8 pad140[0x1C0 - 0x140];
} PlayerData;

typedef struct Cam {
    u8 pad00[4];
    Obj *obj;
    u8 pad08[0x58 - 8];
    Matrix mat;
    u8 pad78[0x98 - 0x78];
    s16 mode;
    s16 x9A;
} Cam;

typedef struct Vec { s32 x; s32 y; s32 z; s32 pad; } Vec;

extern s16 D_80058E06[];
extern s16 D_80058DCC;
extern PlayerData D_8005BF68[];
extern s16 D_8011C36C;
extern Cam *g_CurrentCamera;
extern s32 g_FrameCounter;
extern s32 D_80056994;
extern s32 D_80056AF4;
extern s32 D_80056964;
extern s32 D_80056984;
extern s32 D_80056968;
extern s32 D_80115EE4[];

void Math_CopyMatrixRot(Matrix *, Matrix *);
void Math_RotateMatrixYXZ(Matrix *, s32, s32, s32);
void Obj_DrawModel(Obj *);

void Player_DrawShip(Obj *o) {
    Vec pos;
    Matrix saved;
    Matrix rot;
    PlayerData *pd;
    Matrix *mat;
    s32 flags;
    s32 t;
    s32 f;
    s16 *q;

    q = D_80058E06;
    if (*q != 0) {
        return;
    }
    flags = o->flags;
    if ((flags & 0x20010) == 0x20010 && D_80058DCC == 1) {
        return;
    }
    if ((flags & 0x40010) == 0x40010 && D_80058DCC == 0) {
        return;
    }
    pd = D_8005BF68;
    mat = &o->mat;
    if (flags & 0x20000) {
        pd--;
    }
    Math_CopyMatrixRot(mat, &rot);
    if (D_8011C36C != 0) {
        if (!(o->flags & 0x400000)) {
            Obj_DrawModel(o);
        }
        goto done;
    }
    Math_RotateMatrixYXZ(&rot, o->data->rotX >> 8, o->data->rotY >> 8, o->data->rotZ >> 8);
    Math_CopyMatrixRot(mat, &saved);
    if (g_CurrentCamera->mode == 0 && g_CurrentCamera->obj == o) {
        if (o->flags104 & 0x10000) {
            Math_RotateMatrixYXZ(&rot, pd->rotX, pd->rotY, pd->rotZ);
        }
        if (pd->x16 != 0 && pd->xE != 0) {
            pos.x = o->vx;
            pos.y = o->vy;
            pos.z = o->vz;
            if (pd->color != 0) {
                D_80056964 = pd->color;
            } else {
                if (pd->glow != 0) {
                    D_80056994 = pd->glowSize >> 8;
                    D_80056AF4 = g_FrameCounter << 6;
                    f = pd->glowColor;
                    D_80056964 = f;
                    o->flags |= 2;
                    /* Branch that survives until flow: cuts the cse/cse2 path, which would otherwise fold
                     * q[-29] into a constant and delete q. flow removes the dead assignments, jump2 the branch. */
                    if (f) {
                        t = 0;
                        flags = 0;
                    }
                }
                if (D_80056964 == 0) {
                    D_80056964 = D_80115EE4[q[-29]];
                }
            }
            if (!(o->flags & 0x400000)) {
                pd->shadow->x = pos.x;
                pd->shadow->y = pos.y;
                pd->shadow->z = pos.z;
                D_80056984 = 1;
                D_80056968 = 2;
                if (o->flags104 & 0x10000) {
                    Math_CopyMatrixRot(&g_CurrentCamera->mat, &pd->shadow->mat);
                } else {
                    Math_CopyMatrixRot(&rot, &pd->shadow->mat);
                }
                Obj_DrawModel(pd->shadow);
                D_80056968 = 0;
                D_80056984 = 0;
            }
            D_80115EE4[D_80058DCC] = 0;
            D_80056964 = 0;
            if (pd->glow != 0) {
                D_80056994 = 0;
                o->flags ^= 2;
            }
        }
    } else {
        if (D_80058DCC == pd->index) {
            Math_RotateMatrixYXZ(&rot, pd->rotX, pd->rotY, pd->rotZ);
        }
        if (!(o->flags & 0x400000)) {
            if (g_CurrentCamera->x9A != 0) {
                Math_CopyMatrixRot(&rot, &o->mat);
                Obj_DrawModel(o);
            } else {
                ShipData *data;

                Math_CopyMatrixRot(&rot, &o->mat);
                data = o->data;
                o->x15C = 1;
                o->x158 = 1;
                if (data->doorOpen != 0) {
                    if (data->doorDir != 0) {
                        data->doorPos += 6;
                        if (o->data->doorPos > 0x91) {
                            o->data->doorPos = 0x91;
                            o->data->doorDir ^= 1;
                        }
                    } else {
                        data->doorPos -= 6;
                        if (o->data->doorPos < 0) {
                            o->data->doorPos = 0;
                            o->data->doorDir ^= 1;
                        }
                    }
                    t = o->data->doorPos + 0x14;
                    t = 0xC0 + (t << 8) + (t << 16);
                    D_80056964 = t;
                }
                if (pd->color != 0) {
                    D_80056964 = pd->color;
                } else if (pd->glow != 0) {
                    D_80056994 = pd->glowSize >> 8;
                    D_80056AF4 = g_FrameCounter << 6;
                    D_80056964 = pd->glowColor;
                    o->flags |= 2;
                }
                Obj_DrawModel(o);
                if (pd->glow != 0) {
                    D_80056994 = 0;
                    o->flags ^= 2;
                }
                D_80056964 = 0;
            }
        }
    }
    Math_CopyMatrixRot(&saved, &o->mat);
done:
    if (g_CurrentCamera->obj == o) {
        pd->mat = rot;
    }
}
