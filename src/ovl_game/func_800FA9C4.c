#include "common.h"
/** Weapon_FirePlasmaBurstVolley @ 0x800FA9C4 (GAME.OVL) [confirmed]
 * Disasm: called from Weapon_FireProjectilePrimary (jal 800b3464) if weapon id==0xC and ship+0x104&0x20 (flag
 * set by FireChargedPlasmaBurst); 5 shots Projectile_SpawnFromTemplate from 3 hardpoints (x<-300, center, right)
 * and 2 midpoints, directions 80119F9C, +3 to counters 8005BE48/8005C008, sounds 0x75 and 0x2A.
 */

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct Vec4 {
    s32 x, y, z, w;
} Vec4;

extern u8 *D_80058C98;
extern s32 D_8005BE48[];
extern s32 D_8005C008[];
extern u8 *D_8011C2FC;
extern s16 D_80058DCA;
extern Vec4 D_80119F9C[];
extern u8 D_80118F30[];
void Ship_GetHardpointPos(void *, s32, Vec4 *);
void *Projectile_SpawnFromTemplate(void *, s16 *, s32, s32, Vec4 *);
void Fx_SpawnMuzzleFlash(void *, Vec4 *, s32, s32);
void Snd_PlayAtPosition(void *, s32);

void Weapon_FirePlasmaBurstVolley(void *ship) {
    s32 isPlasma;
    s32 i;
    u8 *type;
    void *proj;
    Vec4 pts[5];
    s16 pos[3];
    Vec4 hp;

    isPlasma = 0;
    if (F(D_80058C98, s16, 0x98) == 0) {
        if (F(ship, s32, 0xFC) & 0x60000) {
            isPlasma = 1;
        }
    }
    if (F(ship, s32, 0xFC) & 0x20000) {
        D_8005BE48[0] += 3;
    } else if (F(ship, s32, 0xFC) & 0x40000) {
        D_8005C008[0] += 3;
    }
    type = D_8011C2FC + F(F(ship, u8 *, 0), s16, 0xC8) * 68;
    for (i = 0; i < F(type, u8, 0x2C); i++) {
        Ship_GetHardpointPos(ship, i, &hp);
        if (hp.z > 0) {
            if (hp.x < -300) {
                pts[0] = hp;
            } else if (hp.x >= 301) {
                pts[4] = hp;
            } else {
                pts[2] = hp;
            }
        }
    }
    i = 0;
    pts[1].x = (pts[0].x + pts[2].x) >> 1;
    pts[1].y = (pts[0].y + pts[2].y) >> 1;
    pts[1].z = (pts[0].z + pts[2].z) >> 1;
    pts[3].x = (pts[2].x + pts[4].x) >> 1;
    pts[3].y = (pts[2].y + pts[2].y) >> 1;
    pts[3].z = (pts[2].z + pts[4].z) >> 1;
    do {
        pos[0] = pts[i].x;
        pos[1] = pts[i].y;
        pos[2] = pts[i].z;
        proj = Projectile_SpawnFromTemplate(ship, pos, 2, 0, &D_80119F9C[i]);
        if (!isPlasma || D_80058DCA >= 2) {
            Fx_SpawnMuzzleFlash(ship, &pts[i], 0x808080, 0x808080);
        }
        if (proj != 0) {
            F(proj, u8 *, 0x6C) = D_80118F30;
            F(proj, s16, 6) >>= 1;
        }
        i++;
    } while (i < 5);
    Snd_PlayAtPosition((u8 *)ship + 0x14, 0x75);
    Snd_PlayAtPosition((u8 *)ship + 0x14, 0x2A);
}
