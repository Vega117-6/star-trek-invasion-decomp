#include "common.h"
/** Projectile_SpawnHardpointMissile @ 0x800B122C (GAME.OVL) [confirmed]
 * All 3 callers (Weapon_FireAllHardpoints, FireChargedPhotonicMissile, FireChargedPolaronBeam) pass class 9 to
 * Proj_Alloc 80071fdc with position from Ship_GetHardpointPos; switch on weapon id 6/0x10/0x12/0x13 installs
 * trail, sound and callback +0x54 (Weapon_OnPhotonicMissileHit, OnWarheadHitSplit, OnWarheadHitArea); damage
 * from table 8011C308+id*0x34 at +0x50/+0x52.
 */

typedef struct Homing {
    s32 target;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u16 w8;
    u16 wA;
    u8 bC;
    u8 bD;
    u8 padE[2];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Homing;

typedef struct Proj {
    u8 pad0[4];
    s16 f4;
    u8 pad6[2];
    u16 flags;
    u8 padA[6];
    struct PlayerMis *owner;
    s32 f14;
    u8 mat[0x14];
    s32 pos2C[3];
    s32 pos38[3];
    s32 vel[3];
    u16 f50;
    u16 f52;
    void (*onHit)(void);
    void *trail;
    u8 pad5C[0x18];
    Homing h;
} Proj;

typedef struct Target {
    u8 pad0[0x100];
    s32 flags100;
} Target;

typedef struct Hardpoint {
    u16 w0, w2, w4;
    u8 pad6[0xE];
    u16 w14;
    u8 pad16[2];
    u16 w18;
    u16 w1A;
    u16 w1C;
    u16 w1E;
    u8 pad20[0xA];
    u16 w2A;
    u8 pad2C[8];
} Hardpoint;

typedef struct Owner {
    u8 pad0[0x50];
    s32 f50;
} Owner;

typedef struct PlayerMis {
    Owner *owner;
    u8 pad4[0x10];
    s32 pos[3];
    u8 pad20[0xDC];
    u32 flags;
    u8 pad100[0xC];
    u8 matrix[0x58];
    s16 f164;
} PlayerMis;

extern s16 D_80058DCC[];
extern s16 D_80058DCA;
extern u8 D_8005BDC4[];
extern u8 D_8005BDB4[];
extern u8 D_8005BDEA[];
extern Hardpoint *D_8011C308;
extern s32 D_80116B0C;
extern Target *g_PlayerShips;
extern Target *D_80115ED8;
extern u8 D_8011E39C[];
extern u8 D_8011E3A0[];
extern u8 D_8011E3A4[];
extern u8 D_8011E3DC[];

void ApplyMatrixLV(u8 *, s32 *, s32 *);
Proj *Proj_Alloc(s32, s32, s32);
s32 Obj_GetSpeed(PlayerMis *);
void *Trail_Spawn(Proj *, s32);
void Snd_PlayAtPosition(s32 *, s32);
void Proj_RegisterIncoming(Proj *);
s32 Math_RandRange(s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Math_CopyMatrixRot(u8 *, u8 *);
void Proj_CreateTargetProxy(Proj *, Target *);
void Weapon_OnWarheadHitSplit(void);
void Weapon_OnWarheadHitArea(void);
void Weapon_OnPhotonicMissileHit(void);

Proj *Projectile_SpawnHardpointMissile(PlayerMis *p, Target *tgt, s32 *offs, s32 *dir, s32 type, s32 arg5, s32 flag) {
    u8 *mat;
    Hardpoint *hp;
    Proj *proj;
    Homing *h;
    s32 pos[3];
    s32 norm[3];
    s32 speed;
    s32 range;
    s32 life;

    if (p->flags & 0x60000) {
        mat = D_8005BDC4 + D_80058DCC[0] * 448;
    } else {
        mat = p->matrix;
    }
    hp = &D_8011C308[type];
    if (offs) {
        ApplyMatrixLV(mat, offs, pos);
    } else {
        pos[2] = 0;
        pos[1] = 0;
        pos[0] = 0;
    }
    pos[0] += p->pos[0];
    pos[1] += p->pos[1];
    pos[2] += p->pos[2];
    proj = Proj_Alloc(p->owner->f50, arg5, type);
    if (proj != 0) {
        proj->owner = p;
        proj->f14 = p->f164;
        proj->flags |= 0x40;
        if (flag) {
            range = hp->w2A;
            life = hp->w18;
            proj->flags |= 0x8;
            proj->f50 = hp->w1E;
            proj->f52 = hp->w1C;
        } else {
            range = hp->w4;
            life = hp->w14;
            proj->f50 = hp->w2;
            proj->f52 = hp->w0;
        }
        proj->pos2C[0] = proj->pos38[0] = pos[0];
        proj->pos2C[1] = proj->pos38[1] = pos[1];
        proj->pos2C[2] = proj->pos38[2] = pos[2];
        proj->f4 = 1000;
        proj->h.b4 = life * 15;
        h = &proj->h;
        speed = Obj_GetSpeed(p);
        do { do { do {
        if (speed > 800) {
            speed = 800;
        }
        } while (0); } while (0); } while (0);
        h->b5 = D_80116B0C;
        D_80116B0C ^= 1;
        h->bC = 0;
        h->bD = D_80058DCC[0];
        h->f10 = *(s16 *)(D_8005BDEA + D_80058DCC[0] * 448);
        switch (type) {
        case 18:
            proj->trail = Trail_Spawn(proj, 0x2050A0);
            if (proj->trail) {
                proj->flags |= 0x2000;
            }
            Snd_PlayAtPosition(&p->pos[0], 0x45);
            proj->onHit = Weapon_OnWarheadHitSplit;
            break;
        case 19:
            proj->trail = Trail_Spawn(proj, 0x804020);
            if (proj->trail) {
                proj->flags |= 0x2000;
            }
            Snd_PlayAtPosition(&p->pos[0], 0x46);
            tgt = 0;
            h->b6 = 5;
            proj->onHit = Weapon_OnWarheadHitArea;
            break;
        case 16:
            proj->trail = Trail_Spawn(proj, 0x807050);
            if (proj->trail) {
                proj->flags |= 0x2000;
            }
            Snd_PlayAtPosition(&p->pos[0], 0x44);
            if (flag == 0) {
                proj->onHit = Weapon_OnPhotonicMissileHit;
            }
            break;
        case 6:
            proj->trail = Trail_Spawn(proj, 0x804080);
            if (proj->trail) {
                proj->flags |= 0x2000;
            }
            Snd_PlayAtPosition(&p->pos[0], 0x5A);
            tgt = 0;
            h->b4 = life * 3;
            break;
        case 7:
        case 8:
        case 9:
        case 21:
        default:
            proj->trail = Trail_Spawn(proj, 0x108040);
            if (proj->trail) {
                proj->flags |= 0x2000;
            }
            Snd_PlayAtPosition(&p->pos[0], 0x48);
            break;
        }
        h->target = (s32)tgt;
        Proj_RegisterIncoming(proj);
        h->w8 = speed + 400;
        range += speed;
        speed = range;
        h->wA = speed;
        if (tgt) {
            h->b7 = 10;
            h->b6 = Math_RandRange(-5, 5) + 10;
        } else {
            Math_NormalizeVector(dir, norm);
            proj->vel[0] = norm[0] * speed >> 12;
            proj->vel[1] = norm[1] * speed >> 12;
            proj->vel[2] = norm[2] * speed >> 12;
        }
        if (p->flags & 0x60000) {
            h->w8 = h->w8 * 3 >> 1;
            h->wA = h->wA * 3 >> 1;
            h->b7 <<= 1;
        }
        Math_CopyMatrixRot(mat, proj->mat);
        if (tgt != 0) {
            if (tgt == g_PlayerShips || (D_80058DCA == 2 && tgt == D_80115ED8) || (tgt->flags100 & 0x100)) {
                Proj_CreateTargetProxy(proj, tgt);
            }
        }
        if (p->flags & 0x60000) {
            if (tgt != 0) {
                if (*(s16 *)(D_8005BDB4 + D_80058DCC[0] * 448) == 1) {
                    if (*(s16 *)(D_8011E3DC + D_80058DCC[0] * 128) == 0) {
                        h->f14 = *(s32 *)(D_8011E39C + D_80058DCC[0] * 128);
                        h->f18 = *(s32 *)(D_8011E3A0 + D_80058DCC[0] * 128);
                        h->f1C = *(s32 *)(D_8011E3A4 + D_80058DCC[0] * 128);
                        goto done;
                    }
                }
            }
        }
        h->f14 = 0;
        h->f18 = 0;
        h->f1C = 0;
    done:;
    }
    return proj;
}
