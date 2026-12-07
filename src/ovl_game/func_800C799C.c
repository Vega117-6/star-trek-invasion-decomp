/** Ship_UpdateHotspotTurrets @ 0x800C799C (GAME.OVL) [confirmed]
 * Brings the player into ship local space: z<-999 (behind) saves at 64 frames with Ship_FireRearHotspotSalvo,
 * otherwise every 2 frames chooses among the type 0 hotspots (short +0x12) the nearest at random 1/4 and fires
 * Projectile_SpawnWithVelocity type 0x898 with lead velocity*8; muzzle flash Fx_SpawnMuzzleFlash.
 */
#include "common.h"

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct { u8 *p; u8 pad[0x60]; } Ent;

extern void ApplyTransposeMatrixLV(void *, s32 *, s32 *);
extern void ApplyMatrixLV(void *, s32 *, s32 *);
extern void VectorNormal(s32 *, s32 *);
extern u16 *Fx_SpawnMuzzleFlash(void *, s32 *, s32, s32);
extern void Projectile_SpawnTurretBolt(void *, s32 *, s32, s32 *, s32);
extern void Ship_FireRearHotspotSalvo(void *);
extern u8 D_8005C9B0[];
extern Ent D_8005C9C4[];
extern u8 *D_80115ED4;
extern s16 D_80058DCE;
extern s32 D_800569BC;
extern s32 D_8005695C;
extern s16 D_8011C36C;

void Ship_UpdateHotspotTurrets(u8 *ship) {
    s32 d[3];
    s32 v[3];
    s32 w[3];
    s32 pos[3];
    u8 *entry;
    u8 *hot;
    u8 *h2;
    u8 *part;
    u8 *best;
    u8 *p2;
    u8 *m;
    u16 *flash;
    s32 bestDist;
    s32 i;
    s32 frame;
    s32 type;

    entry = D_8005C9B0 + FIELD(ship, s16, 0x160) * 100;
    d[0] = FIELD(D_80115ED4, s32, 0x14) - FIELD(ship, s32, 0x14);
    d[1] = FIELD(D_80115ED4, s32, 0x18) - FIELD(ship, s32, 0x18);
    d[2] = FIELD(D_80115ED4, s32, 0x1C) - FIELD(ship, s32, 0x1C);
    ApplyTransposeMatrixLV(ship + 0x10C, d, d);
    d[0] >>= FIELD(ship, s8, 0xD);
    d[1] >>= FIELD(ship, s8, 0xD);
    d[2] >>= FIELD(ship, s8, 0xD);
    if (d[2] >= -999) {
        FIELD(ship, s32, 0x104) |= 0x1000;
        FIELD(ship, s32, 0x100) |= 2;
    } else {
        FIELD(ship, s32, 0x104) &= ~0x1000;
        FIELD(ship, s32, 0x100) &= ~2;
    }
    if (D_80058DCE == 0) {
        frame = D_800569BC;
        if ((frame & 1) == 0) {
            if (d[2] >= -999) {
                bestDist = 0x7FFFFFFF;
                best = 0;
                for (i = 0, hot = *(u8 **)(entry + 0x3C), h2 = hot; i < FIELD(entry, s16, 0x36);) {
                    if (FIELD(h2, s16, 0x12) == 0) {
                        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
                        if ((D_8005695C & 3) == 0) {
                            part = D_8005C9C4[FIELD(ship, s16, 0x160)].p + FIELD(h2, s16, 0x10) * 60;
                            v[0] = (FIELD(part, s32, 8) + FIELD(hot, s16, 0) - d[0]) >> 3;
                            v[1] = (FIELD(part, s32, 0xC) + FIELD(h2, s16, 2) - d[1]) >> 3;
                            v[2] = (FIELD(part, s32, 0x10) + FIELD(h2, s16, 4) - d[2]) >> 3;
                            {
                                s32 dist = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
                                if (dist < bestDist) {
                                    bestDist = dist;
                                    best = h2;
                                }
                            }
                        }
                    }
                    i++;
                    h2 += 0x14;
                    hot += 0x14;
                }
                if (best != 0) {
                    m = ship + 0x10C;
                    p2 = D_8005C9C4[FIELD(ship, s16, 0x160)].p + FIELD(best, s16, 0x10) * 60;
                    v[0] = d[0] - (FIELD(p2, s32, 8) + FIELD(best, s16, 0));
                    v[1] = d[1] - (FIELD(p2, s32, 0xC) + FIELD(best, s16, 2));
                    v[2] = d[2] - (FIELD(p2, s32, 0x10) + FIELD(best, s16, 4));
                    ApplyMatrixLV(m, v, v);
                    pos[0] = (FIELD(p2, s32, 8) + FIELD(best, s16, 0)) << FIELD(ship, s8, 0xD);
                    pos[1] = (FIELD(p2, s32, 0xC) + FIELD(best, s16, 2)) << FIELD(ship, s8, 0xD);
                    pos[2] = (FIELD(p2, s32, 0x10) + FIELD(best, s16, 4)) << FIELD(ship, s8, 0xD);
                    flash = Fx_SpawnMuzzleFlash(ship, pos, 0x20A0A0, 0x606060);
                    *flash |= 2;
                    ApplyMatrixLV(m, pos, pos);
                    pos[0] += FIELD(ship, s32, 0x14);
                    pos[1] += FIELD(ship, s32, 0x18);
                    pos[2] += FIELD(ship, s32, 0x1C);
                    w[0] = FIELD(D_80115ED4, s32, 0x20) - FIELD(ship, s32, 0x20);
                    w[1] = FIELD(D_80115ED4, s32, 0x24) - FIELD(ship, s32, 0x24);
                    w[2] = FIELD(D_80115ED4, s32, 0x28) - FIELD(ship, s32, 0x28);
                    ApplyTransposeMatrixLV(m, w, w);
                    w[0] >>= FIELD(ship, s8, 0xD);
                    w[1] >>= FIELD(ship, s8, 0xD);
                    w[2] >>= FIELD(ship, s8, 0xD);
                    v[0] += (d[0] - w[0]) << 3;
                    v[1] += (d[1] - w[1]) << 3;
                    v[2] += (d[2] - w[2]) << 3;
                    VectorNormal(v, v);
                    if (D_8011C36C == 0) {
                        Projectile_SpawnTurretBolt(ship, v, 0x898, pos, 6);
                    }
                }
            } else if ((frame & 0x3F) == 0) {
                Ship_FireRearHotspotSalvo(ship);
            }
        }
    }
}
