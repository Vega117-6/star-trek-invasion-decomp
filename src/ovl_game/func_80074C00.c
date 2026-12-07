/** Proj_UpdateMissile @ 0x80074C00 (GAME.OVL) [confirmed]
 * Class 10 list (g8011a4c4): short lifetime +0x80 (Proj_Kill at <=0), for age +0x86<30 trail Fx_SpawnSparkJet
 * (first 10 with 3..6 jets), int speed +0x74 += 400 up to +0x78 and advance = Z column * (v>>8)>>12, homes on
 * +0x7c with ratan2/Math_ClampAbs(+0x84, grows), delay +0x82; loses the target if angle >0x400 or +0xc==0, and
 * Trail_Register(+0x58).
 */
#include "common.h"

typedef struct Target {
    u8 pad0[0xC];
    s8 alive;
    u8 pad1[7];
    s32 pos[3];
} Target;
typedef struct Trail { u8 pad[0x12]; s16 flag; } Trail;
typedef struct MissileState {
    s32 speed;
    s32 maxSpeed;
    Target *target;
    u16 timer;
    s16 delay;
    s16 turn;
    s16 age;
} MissileState;
typedef struct Proj Proj;
struct Proj {
    u8 type;
    u8 pad0[0x17];
    s32 mat[1];
    s16 dirX;
    u8 pad1[4];
    s16 dirY;
    u8 pad2[4];
    s16 dirZ;
    u8 pad3[2];
    s32 pos[3];
    u8 pad4[0xC];
    s32 vel[3];
    u8 pad5[8];
    Trail *trail;
    u8 pad6[4];
    Proj *next;
    u8 pad7[0x10];
    MissileState m;
};

extern s32 g_RandomSeed;
extern s16 D_80058DCC;
void Proj_Kill(Proj *p);
void Fx_SpawnSparkJet(s32 *pos, s32 *dir, s32 count, s32 a, s32 b, s32 c, s32 d);
void ApplyTransposeMatrixLV(s32 *m, s32 *in, s32 *out);
s32 ratan2(s32 y, s32 x);
s32 Math_ClampAbs(s32 v, s32 lim);
void Math_RotateMatrixYXZ(s32 *m, s32 a, s32 b, s32 c);
void Trail_Register(s32 *pos, Trail *t, s32 *m);

void Proj_UpdateMissile(Proj *p) {
    s32 d[3];
    MissileState *m;
    s32 rx;
    s32 ry;
    s32 seed;
    s32 *mat;
    s32 cl;
    s32 count;
    s32 r;

    for (; p != 0; p = p->next) {
        if (p->type == 0) {
            continue;
        }
        m = &p->m;
        m->timer--;
        if ((s16)m->timer <= 0) {
            Proj_Kill(p);
            continue;
        }
        if (D_80058DCC == 0) {
            m->age++;
            if (m->age < 30) {
                d[0] = p->dirX;
                d[1] = p->dirY;
                d[2] = p->dirZ;
                count = 1;
                if (m->age < 10) {
                    seed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
                    r = seed & 3;
                    do { g_RandomSeed = seed; } while (0);
                    count = r + 3;
                }
                Fx_SpawnSparkJet(p->pos, d, count, 100, 0x5050, 30, 32);
            }
            if (m->speed < m->maxSpeed) {
                m->speed += 0x190;
            }
            if (m->target != 0) {
                if (m->target->alive == 0) {
                    m->target = 0;
                    m->timer = 90;
                    if (p->trail != 0) {
                        p->trail->flag = 1;
                    }
                    p->vel[0] = (p->dirX * (m->speed >> 8)) >> 12;
                    p->vel[1] = (p->dirY * (m->speed >> 8)) >> 12;
                    p->vel[2] = (p->dirZ * (m->speed >> 8)) >> 12;
                } else {
                    if (m->delay != 0) {
                        m->delay--;
                    } else {
                        d[0] = m->target->pos[0] - p->pos[0];
                        d[1] = m->target->pos[1] - p->pos[1];
                        d[2] = m->target->pos[2] - p->pos[2];
                        mat = p->mat;
                        ApplyTransposeMatrixLV(mat, d, d);
                        rx = ratan2(d[0], d[2]);
                        ry = ratan2(-d[1], __builtin_abs(d[2]));
                        cl = Math_ClampAbs(rx, m->turn);
                        Math_RotateMatrixYXZ(mat, cl, Math_ClampAbs(ry, m->turn), 0);
                        m->turn++;
                        if (__builtin_abs(rx) > 0x400) {
                            m->target = 0;
                            p->vel[0] = (p->dirX * (m->speed >> 8)) >> 12;
                            p->vel[1] = (p->dirY * (m->speed >> 8)) >> 12;
                            p->vel[2] = (p->dirZ * (m->speed >> 8)) >> 12;
                        }
                    }
                    p->pos[0] += (p->dirX * (m->speed >> 8)) >> 12;
                    p->pos[1] += (p->dirY * (m->speed >> 8)) >> 12;
                    p->pos[2] += (p->dirZ * (m->speed >> 8)) >> 12;
                }
            }
            if (m->target == 0) {
                p->pos[0] += p->vel[0];
                p->pos[1] += p->vel[1];
                p->pos[2] += p->vel[2];
            }
        }
        if (p->trail != 0) {
            Trail_Register(p->pos, p->trail, p->mat);
        }
    }
}
