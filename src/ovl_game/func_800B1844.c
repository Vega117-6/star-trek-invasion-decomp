/** Projectile_SpawnTorpedo @ 0x800B1844 (GAME.OVL) [confirmed]
 * Proj_Alloc class 3 (homing missile, Proj_UpdateHoming) with index 0/1 of table 80116AEC passed by
 * Weapon_FirePhotonTorpedo and Weapon_FireQuantumTorpedo (and by Ship_FireHotspotSalvoAtPlayer 800C77CC);
 * colours +0x78..+0x80 tinted per race with Color_ScaleByIntensity on 80116B30; without a target it flies
 * straight, with a target it creates a Trail and guides via +0x88..+0x90.
 */
#include "common.h"

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern void Snd_PlayAtPosition(void *, s32);
extern void ApplyMatrixLV(void *, s32 *, s32 *);
extern u8 *Proj_Alloc(s32, s32, s32);
extern s32 Math_RandRangeSigned(s32, s32);
extern s32 Math_RandRange(s32, s32);
extern s32 Color_ScaleByIntensity(s32, s32);
extern s32 Obj_GetSpeed(void *);
extern void *Trail_Create(s32, s32, s32, s32, s32, s32);
extern void Math_CopyMatrixRot(void *, void *);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void Proj_RegisterIncoming(void *);
extern void Proj_CreateTargetProxy(void *, void *);
extern void Fx_SpawnMuzzleFlash(void *, s32 *, s32, s32);

extern u8 *D_80116AEC[];
extern u8 D_8005BDC4[];
extern u8 D_8005BDB4[];
extern s16 D_80058DCC[];
extern s16 D_80058DCA;
extern s32 D_80115EE4;
extern s32 D_80115EE8;
extern u8 *D_8011C308;
extern u8 *D_8011C2FC;
extern s32 D_80116B30[];
extern s32 D_80116B44;
extern u8 *D_80115ED4;
extern u8 *D_80115ED8;
extern u8 D_8011E39C[];
extern u8 D_8011E3A0[];
extern u8 D_8011E3A4[];
extern u8 D_8011E3DC[];

u8 *Projectile_SpawnTorpedo(u8 *src, u8 *tgt, s32 *posArg, s32 *dir, s32 idx) {
    s32 vec[3];
    s32 tmp[3];
    u8 *def;
    u8 *mat;
    u8 *weapon;
    u8 *p;
    u8 *w;
    s16 kind;
    s32 speed;
    s32 inten;
    s32 flags;
    s32 n;
    s32 snd;
    u8 *spos;

    def = D_80116AEC[idx];
    flags = FIELD(src, s32, 0xFC);
    if (flags & 0x60000) {
        mat = D_8005BDC4 + D_80058DCC[0] * 448;
        if (flags & 0x20000) {
            D_80115EE4 = 0xA0A0A0;
        } else {
            D_80115EE8 = 0xA0A0A0;
        }
    } else {
        mat = src + 0x10C;
    }
    if (FIELD(def, s32, 0) == 0xF) {
        spos = src + 0x14;
        Snd_PlayAtPosition(spos, 0x24);
    } else {
        snd = 0xB;
        spos = src + 0x14;
        Snd_PlayAtPosition(spos, snd);
    }
    weapon = D_8011C308 + FIELD(def, s32, 0) * 52;
    if (FIELD(src, u8 *, 0) != 0) {
        kind = D_8011C2FC[FIELD(FIELD(FIELD(src, u8 *, 0), u8 *, 0x50), u8, 0x1A) * 68 + 0x2D];
    } else {
        kind = 0;
    }
    if (posArg != 0) {
        ApplyMatrixLV(mat, posArg, vec);
    } else {
        vec[2] = 0;
        vec[1] = 0;
        vec[0] = 0;
    }
    vec[0] += FIELD(src, s32, 0x14);
    vec[1] += FIELD(src, s32, 0x18);
    vec[2] += FIELD(src, s32, 0x1C);
    p = Proj_Alloc(FIELD(FIELD(src, u8 *, 0), s32, 0x50), 3, FIELD(def, s32, 0));
    if (p != 0) {
        FIELD(p, u16, 8) |= 0x40;
        FIELD(p, u8 *, 0x10) = src;
        FIELD(p, s32, 0x14) = FIELD(src, s16, 0x164);
        FIELD(p, s32, 0x2C) = FIELD(p, s32, 0x38) = vec[0];
        FIELD(p, s32, 0x30) = FIELD(p, s32, 0x3C) = vec[1];
        FIELD(p, s32, 0x34) = FIELD(p, s32, 0x40) = vec[2];
        FIELD(p, s16, 4) = 0xDAC;
        FIELD(p, u8, 0x87) = idx;
        w = p + 0x74;
        FIELD(p, s8, 0x84) = Math_RandRangeSigned(FIELD(def, s16, 4), FIELD(def, s16, 6)) >> 4;
        FIELD(p, s8, 0x85) = Math_RandRangeSigned(FIELD(def, s16, 4), FIELD(def, s16, 6)) >> 4;
        FIELD(p, s8, 0x86) = Math_RandRangeSigned(FIELD(def, s16, 4), FIELD(def, s16, 6)) >> 4;
        FIELD(p, u8, 0x8A) = 0;
        FIELD(p, u8, 0x8B) = 0;
        FIELD(p, u8, 0x8C) = 0;
        if (kind == 0) {
            FIELD(p, s32, 0x78) = FIELD(def, s32, 0xC);
            FIELD(p, s32, 0x7C) = FIELD(def, s32, 0x10);
            FIELD(p, s32, 0x80) = FIELD(def, s32, 0x14);
        } else {
            if (FIELD(def, s32, 0) != 0xF) {
                inten = D_80116B30[kind];
            } else {
                inten = D_80116B44;
            }
            FIELD(w, s32, 4) = Color_ScaleByIntensity(FIELD(def, s32, 0xC), inten);
            FIELD(w, s32, 8) = Color_ScaleByIntensity(FIELD(def, s32, 0x10), inten);
            FIELD(w, s32, 0xC) = Color_ScaleByIntensity(FIELD(def, s32, 0x14), inten);
        }
        FIELD(w, u8, 0x19) = FIELD(weapon, u16, 0x14) * 15;
        speed = Obj_GetSpeed(src);
        FIELD(w, u8 *, 0) = tgt;
        if (tgt != 0) {
            n = D_80058DCA == 1 ? 0x11 : 0xB;
            FIELD(p, void *, 0x58) = Trail_Create(0, 0, n, FIELD(w, s32, 4), 0, 8);
            if (FIELD(p, void *, 0x58) != 0) {
                FIELD(p, u16, 8) |= 0x1000;
            }
            FIELD(w, u16, 0x1A) = speed + 0x190;
            FIELD(w, u8, 0x15) = 10;
            FIELD(w, u16, 0x1C) = FIELD(weapon, u16, 4) + speed;
            FIELD(w, u8, 0x14) = Math_RandRange(-5, 5) + 10;
            Math_CopyMatrixRot(mat, p + 0x18);
        } else {
            Math_NormalizeVector(dir, tmp);
            FIELD(p, s32, 0x44) = (tmp[0] * (speed + FIELD(weapon, u16, 4))) >> 12;
            FIELD(p, s32, 0x48) = (tmp[1] * (speed + FIELD(weapon, u16, 4))) >> 12;
            FIELD(p, s32, 0x4C) = (tmp[2] * (speed + FIELD(weapon, u16, 4))) >> 12;
        }
        Proj_RegisterIncoming(p);
        if (FIELD(src, s32, 0xFC) & 0x60000) {
            FIELD(w, u16, 0x1A) = (FIELD(w, u16, 0x1A) * 3) >> 1;
            FIELD(w, u16, 0x1C) = (FIELD(w, u16, 0x1C) * 3) >> 1;
            FIELD(w, u8, 0x15) <<= 1;
        }
        if (tgt != 0) {
            if (tgt == D_80115ED4 || (D_80058DCA == 2 && tgt == D_80115ED8) || (FIELD(tgt, s32, 0x100) & 0x100)) {
                Proj_CreateTargetProxy(p, tgt);
            }
        }
        Fx_SpawnMuzzleFlash(src, posArg, FIELD(w, s32, 4), FIELD(w, s32, 8));
        if (FIELD(src, s32, 0xFC) & 0x60000) {
            if (tgt != 0) {
                if (*(s16 *)(D_8005BDB4 + D_80058DCC[0] * 448) == 1) {
                    if (*(s16 *)(D_8011E3DC + D_80058DCC[0] * 128) == 0) {
                        FIELD(w, s32, 0x20) = *(s32 *)(D_8011E39C + D_80058DCC[0] * 128);
                        FIELD(w, s32, 0x24) = *(s32 *)(D_8011E3A0 + D_80058DCC[0] * 128);
                        FIELD(w, s32, 0x28) = *(s32 *)(D_8011E3A4 + D_80058DCC[0] * 128);
                        goto done;
                    }
                }
            }
        }
        FIELD(w, s32, 0x20) = 0;
        FIELD(w, s32, 0x24) = 0;
        FIELD(w, s32, 0x28) = 0;
    done:;
    }
    return p;
}
