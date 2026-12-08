#include "common.h"
/** Borg_UpdateSweepBeams @ 0x80105C54 (GAME.OVL) [confirmed]
 * Length 180000*f/4096 (8011A058), sets the 3 beams 8012062C of each odd pod in a fan (8011A05C=40000) along
 * +0x110/+0x116/+0x11C; if the player is within the length and dot>0xED8 Ship_ApplyDamage 25, red flash, camera
 * shake.
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x50 - 0x20];
    s32 f50;
    u8 pad54[0x110 - 0x54];
    s16 dx;
    s16 pad112;
    s16 pad114;
    s16 dy;
    s16 pad118;
    s16 pad11A;
    s16 dz;
} Ship;

typedef struct Owner { Ship *ship; } Owner;

typedef struct BeamRef {
    u8 pad0[0xC];
    s32 damage;
    u8 pad10[4];
    Owner *owner;
} BeamRef;

extern void Beam_SetTargetPoint(void *, s32 *);
extern void Cam_StartShake(s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern void Fx_SpawnExplosionAtPoint(s32 *, s32, s32);
extern void Fx_SpawnSparkBurst(s32 *, s32, s32, s32, s32);
extern u32 Math_ApproxDistance3(s32, s32, s32);
extern s32 Math_DotProduct(s32 *, s32 *);
extern void Math_NormalizeVector(s32 *, s32 *);
extern s32 Math_RandRange(s32, s32);
extern void Ship_ApplyDamage(Ship *, s32, s32 *, s32 *, s32, s32, s32);
extern Ship *g_PlayerShips;
extern s32 D_8011A058;
extern s32 D_8011A05C;
extern Ship *D_8011FDA0[];
extern s32 D_8011FDB8;
extern BeamRef *D_8012062C[][3];
void Borg_UpdateSweepBeams(s32 arg0) {
    s32 v[3];
    s32 w[3];
    s32 range;
    s32 spread;
    s32 ang;
    s32 i;
    s32 j;
    s32 off;
    s32 ofs;
    Ship **sp;
    Ship **q;
    void **row;
    s32 third;
    BeamRef *b;
    Ship *o;
    s32 t;
    Ship **p2;
    u8 *base;
    s32 off2;
    s32 *wp;
    s32 prod;
    s32 k;
    void *bp;
    s32 t2;
    s32 vy;

    range = (D_8011A058 * arg0) >> 12;
    ang = D_8011FDB8 & 0xFFF;
    if (range > 0xEA60) {
        if ((u32)(ang - 0x401) < 0x7FF) {
            ang = __builtin_abs(ang - 0x800);
            range = (((range - 0xEA60) * ang) >> 10) + 0xEA60;
        }
    }
    spread = (D_8011A05C * arg0) >> 12;
    i = 0;
    sp = D_8011FDA0;
    off = 0;
    for (; i < 6; i++, sp++) {
        if (i & 1) {
            if (*sp != 0) {
                base = (u8 *)third;
                v[0] = (*sp)->dx;
                v[1] = (*sp)->dy;
                v[2] = (*sp)->dz;
                j = 0;
                ofs = -spread / 2;
                q = sp;
                third = spread / 3;
                base = (u8 *)D_8012062C;
            inner:
                t = v[0] * range;
                vy = v[1];
                if (j) { k = 0; k = 1; }
                w[0] = (*q)->x + (t >> 12);
                prod = (vy * range) >> 12;
                w[1] = (*q)->y + prod + ofs;
                prod = (v[2] * range) >> 12;
                t2 = (*q)->z + prod;
                do { row = (void **)(off + (s32)base); } while (0);
                w[2] = t2;
                Beam_SetTargetPoint(row[j], w);
                ofs += third;
                j++;
                if (j < 3) goto inner;
            }
            off += 12;
        }
    }
    k = 0;
    for (i = 0; i < 6; i++) {
        if (i & 1) {
            if (D_8011FDA0[i] != 0 && D_8012062C[k][0] != 0) {
                v[0] = D_8011FDA0[i]->dx;
                v[1] = D_8011FDA0[i]->dy;
                v[2] = D_8011FDA0[i]->dz;
                w[0] = g_PlayerShips->x - D_8011FDA0[i]->x;
                w[1] = g_PlayerShips->y - D_8011FDA0[i]->y;
                w[2] = g_PlayerShips->z - D_8011FDA0[i]->z;
                if (Math_ApproxDistance3(w[0], w[1], w[2]) < range) {
                    Math_NormalizeVector(w, w);
                    if (Math_DotProduct(w, v) >= 0xED9) {
                        Ship_ApplyDamage(g_PlayerShips, D_8012062C[k][0]->owner->ship->f50,
                                         &g_PlayerShips->x, w, 0x19, 0x19, D_8012062C[k][0]->damage);
                        Fx_AddScreenFlash(0x14, 0, 0);
                        Cam_StartShake(3, 7);
                        if (Math_RandRange(0, 10) == 0) {
                            w[0] = Math_RandRange(-4000, 4000) + g_PlayerShips->x;
                            w[1] = Math_RandRange(-4000, 4000) + g_PlayerShips->y;
                            w[2] = Math_RandRange(-4000, 4000) + g_PlayerShips->z;
                            Fx_SpawnSparkBurst(w, 0x10, 0, 0x808080, 0xF);
                            Fx_SpawnExplosionAtPoint(w, 0, 0x808080);
                        }
                    }
                }
            }
            k++;
        }
    }
}
