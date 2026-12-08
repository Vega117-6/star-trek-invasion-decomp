#include "common.h"
/** Proj_FireFromShip @ 0x800723EC (GAME.OVL) [confirmed]
 * Proj_Alloc(*(ship)+0x50, class param_4, type param_8); pos = ship pos (obj+0x14, or average with prev if flag
 * +0xfc&0x60000 and DAT_80058c98+0x98==0) + short offset param_6 rotated with ApplyMatrix and scaled by byte
 * +0xd; velocity +0x44..4c = Z column (shorts +4,+10,+0x10) of matrix param_3 * param_5 >>12 (with ±0x100
 * dispersion via LCG 8005695c if +0x104&0x8000); lifetime +6 = weapon table +0x14 * 0x1e; flag +8 |0x200 or
 * |0x400 for the player.
 */

typedef struct Ship Ship;
typedef struct Camera { u8 pad[0x98]; s16 mode; } Camera;
typedef struct Proj {
    u8 type;
    u8 pad1[5];
    s16 life;
    u16 flags;
    u8 pad2[6];
    Ship *owner;
    s32 ownerId;
    u8 pad3[0x14];
    s32 pos[3];
    s32 pos2[3];
    s32 vel[3];
    u8 pad4[0x1C];
    s32 unk6C;
} Proj;
typedef struct Def { u8 pad[0x14]; u16 life; u8 pad2[0x1E]; } Def;
typedef struct Parent { u8 pad[0x50]; s32 id; u8 pad2[0xF0]; s16 f144; } Parent;
struct Ship {
    Parent *parent;
    u8 pad0[9];
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    s32 posB[3];
    u8 pad2[0xD0];
    s32 flagsFC;
    s32 flags100;
    s32 flags104;
    u8 pad3[0x5C];
    s16 f164;
};

extern Camera *g_CurrentCamera;
extern volatile s32 g_RandomSeed;
extern Def *D_8011C308;
extern s32 D_8011E540;
extern Ship *g_PlayerShips;
void ApplyMatrix(void *m, u16 *in, s32 *out);
Proj *Proj_Alloc(s32 a, s32 b, s32 c);

Proj *Proj_FireFromShip(Ship *ship, void *mtx, s16 *dir, s32 type, s32 speed, u16 *off, s32 doShift, s32 defIdx) {
    s32 v[3];
    u16 o[3];
    s32 half;
    Proj *p;
    s32 s;

    half = 0;
    if (ship->flagsFC & 0x60000) {
        half = g_CurrentCamera->mode == 0;
    }
    if (ship->parent == 0) {
        return 0;
    }
    ship->parent->f144 = 0;
    p = Proj_Alloc(ship->parent->id, type, defIdx);
    if (p != 0) {
        p->owner = ship;
        p->ownerId = ship->f164;
        if (half) {
            p->pos[0] = p->pos2[0] = (ship->pos[0] + ship->posB[0]) / 2;
            p->pos[1] = p->pos2[1] = (ship->pos[1] + ship->posB[1]) / 2;
            s = (ship->pos[2] + ship->posB[2]) / 2;
        } else {
            p->pos[0] = p->pos2[0] = ship->pos[0];
            p->pos[1] = p->pos2[1] = ship->pos[1];
            s = ship->pos[2];
        }
        p->pos[2] = p->pos2[2] = s;
        if (off != 0) {
            o[0] = off[0];
            o[1] = off[1];
            if (half) {
                o[2] = 0;
            } else {
                o[2] = off[2];
            }
            ApplyMatrix(mtx, o, v);
            if (doShift != 0) {
                s16 n;
                n = __builtin_abs(ship->shift);
                if (ship->shift < 0) {
                    v[0] >>= n;
                    v[1] >>= n;
                    v[2] >>= n;
                } else {
                    v[0] <<= n;
                    v[1] <<= n;
                    v[2] <<= n;
                }
            }
            p->pos[0] += v[0];
            p->pos[1] += v[1];
            p->pos[2] += v[2];
        }
        if (!(ship->flags104 & 0x8000)) {
            p->vel[0] = (dir[2] * speed) >> 12;
            p->vel[1] = (dir[5] * speed) >> 12;
            p->vel[2] = (dir[8] * speed) >> 12;
        } else {
            s32 seed = g_RandomSeed;
            s32 a, b, c, t0, t1, t2;
            t0 = dir[2] - 0x100;
            a = ((-seed) >> 3) ^ (seed << 5);
            t0 += a & 0x1FF;
            p->vel[0] = (t0 * speed) >> 12;
            t1 = dir[5] - 0x100;
            b = ((-a) >> 3) ^ (a << 5);
            t1 += b & 0x1FF;
            p->vel[1] = (t1 * speed) >> 12;
            t2 = dir[8] - 0x100;
            c = ((-b) >> 3) ^ (b << 5);
            t2 += c & 0x1FF;
            p->vel[2] = (t2 * speed) >> 12;
            g_RandomSeed = a;
            g_RandomSeed = b;
            g_RandomSeed = c;
        }
        p->type = type;
        p->life = D_8011C308[defIdx].life * 30;
        p->unk6C = 0;
        if (D_8011E540 != 0) {
            if (ship == g_PlayerShips) {
                if (ship->flags100 & 0x2000000) {
                    p->flags |= 0x400;
                } else {
                    p->flags |= 0x200;
                }
            }
        }
    }
    return p;
}
