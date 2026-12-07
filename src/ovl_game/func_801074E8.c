/** Borg_UpdateWavePhase @ 0x801074E8 (GAME.OVL) [confirmed]
 * Wave phase: states 0..4 (green halo 801206C0, pod radius +0x58 up to 0xA000, rsin*0x5000 oscillation of radius
 * 80120658 and height 80120654, 300 and 180 frames); 1 time in 4 the nearest pod fires
 * Turret_FireLeadShotAtPlayer (radius 230000); returns 1 at end.
 */
#include "common.h"

typedef struct Obj {
    u8 p0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 p20[0x1C];
    s32 f3C;
    u8 p40[0x18];
    s32 f58;
    s32 f5C;
} Obj;

typedef struct Vec8 {
    u8 b[8];
} Vec8;

extern Obj *D_8011FDA0[];
extern Obj *D_80115ED4;
extern Vec8 D_8006CF88;
extern s32 D_80120654;
extern s32 D_80120658;
extern u16 D_801206B0[];
extern s16 D_801206B2;
extern s16 D_801206B4;
extern s16 D_801206B6[];
extern s32 D_801206C0[];

s32 rsin(s32 a);
void Borg_UpdateRingPods(void);
s32 Borg_AnyRingPodAlive(void);
s32 Math_RandRange(s32 a, s32 b);
u32 Math_ApproxDistance3(s32 a, s32 b, s32 cd);
void Fx_DrawGlowRing(s32 *pos, s32 color, s32 a, s32 b, s32 cd);
void Turret_FireLeadShotAtPlayer(Obj *o, Vec8 *v, s32 a, s32 b);

s32 Borg_UpdateWavePhase(void) {
    s32 sinv;
    s32 ret;
    s32 fire;
    s32 i;
    s32 flag;
    s32 c0, c2, cd;
    s32 cb;
    s32 cg;
    s32 cr;
    s32 lim;
    Obj **ships;
    Obj **waveShips;
    s32 *p58;
    Obj *o;
    s32 d[3];
    Vec8 local;

    ret = 0;
    local = D_8006CF88;
    D_801206B6[0] = D_801206B6[0] - 1;
    fire = 0;
    switch (D_801206B4) {
    case 0:
        c0 = D_801206C0[0];
        cb = c0 >> 16;
        cg = (c0 >> 8) & 0xFF;
        cr = c0 & 0xFF;
        cg += 2;
        D_801206C0[0] = (cb << 16) | (cg << 8) | cr;
        if ((&D_801206B4)[1] <= 0) {
            D_801206B4 = 1;
            (&D_801206B4)[1] = 0x12C;
            i = 0;
            ships = (Obj **)((u8 *)D_801206C0 - 0x920);
            for (; i < 6; i++) {
                if (ships[i] != 0) {
                    ships[i]->f5C = 0;
                }
            }
        }
        break;
    case 1:
        flag = 0;
        i = 0;
        lim = 0xA000;
        waveShips = D_8011FDA0;
        fire = 0;
        lim = 0xA000;
        for (; i < 6; i++) {

            if ((*waveShips) != 0) {
                (*waveShips)->f58 += 0x1C7;
                if ((*waveShips)->f58 > 0x9FFF) {
                    (*waveShips)->f58 = lim;
                }
                (*waveShips)->f5C += 0x40;
                if (((*waveShips)->f5C & 0x7FF) == 0) {
                    flag = 1;
                }
                sinv = rsin((*waveShips)->f5C & 0xFFF);
                sinv = (sinv * 5) << 12 >> 12;
                *(s32 *)((u8 *)&D_80120658 + fire) = sinv + ((*waveShips)->f58 + lim);
            }
            waveShips++;
            fire += 8; fire += 8;
        }
        fire = 1;
        if (D_801206B6[0] <= 0) {
            if (flag != 0) {
                D_801206B4 = 3;
                D_801206B6[0] = 0xB4;
            }
        }
        break;
    case 3:
        flag = 0;
        i = 0;
        fire = 0;
        for (; i < 6; i++) {

            if (D_8011FDA0[i] != 0) {
                D_8011FDA0[i]->f5C += 0x40;
                if ((D_8011FDA0[i]->f5C & 0x7FF) == 0) {
                    flag = 1;
                }
                sinv = rsin(D_8011FDA0[i]->f5C & 0xFFF);
                sinv = (sinv * 5) << 12 >> 12;
                *(s32 *)((u8 *)&D_80120654 + fire) = sinv;
            }
            fire += 8; fire += 8;
        }
        fire = 1;
        if (D_801206B6[0] <= 0) {
            if (flag != 0) {
                D_801206B4 = 4;
                D_801206B6[0] = 0xB4;
            }
        }
        break;
    case 4:
        flag = 0;
        i = 0;
        fire = 0;
        for (; i < 6; i++) {

            if (D_8011FDA0[i] != 0) {
                D_8011FDA0[i]->f5C += 0x40;
                if ((D_8011FDA0[i]->f5C & 0x7FF) == 0) {
                    flag = 1;
                }
                sinv = rsin(D_8011FDA0[i]->f5C & 0xFFF);
                sinv = (sinv * 5) << 12 >> 12;
                *(s32 *)((u8 *)&D_80120654 + fire) = sinv;
                if (i & 1) {
                    *(s32 *)((u8 *)&D_80120654 + ((u32)i >> 31 >> 1 | fire)) = -sinv;
                }
            }
            fire += 8; fire += 8;
        }
        fire = 1;
        if (D_801206B6[0] <= 0) {
            if (flag != 0) {
                D_801206B4 = 2;
                D_801206B6[0] = 0x3C;
            }
        }
        break;
    case 2:
        {
        s32 indexOffset;
        s32 lim2;
        i = 0;
        lim2 = 0xA000;
        c2 = D_801206C0[0];
        cb = c2 >> 16;
        cg = (c2 >> 8) & 0xFF;
        cr = c2 & 0xFF;
        cg -= 2;
        D_801206C0[0] = (cb << 16) | (cg << 8) | cr;
        ships = (Obj **)((u8 *)D_801206C0 - 0x920);
        p58 = (s32 *)((u8 *)D_801206C0 - 0x68);
        for (; i < 6; i++) {
            if (ships[i] != 0 && (i & 1)) {
                *p58 -= 0x1F4;
                indexOffset = ((u32)i >> 31 >> 1 | (i << 4));
                if (*p58 <= lim2) {
                    *(s32 *)((u8 *)&D_80120658 + indexOffset) = lim2;
                }
            }
            p58 += 4;
        }
        if (D_801206B6[0] <= 0) {
            ret = 1;
        }
        }
        break;
    }
    {
        u16 *pb;
        Obj **pp;
        u8 *base;

        pb = D_801206B0;
        *pb = *pb + D_801206B2;
        Borg_UpdateRingPods();
        if (D_801206C0[0] != 0) {
            i = 0;
            pp = (Obj **)((u8 *)pb - 0x910);
            base = (u8 *)pp;
            for (; i < 6; i++) {
                o = *pp;
                if (o != 0) {
                    flag = (o->f3C << 8) / 150;
                    cd = *(s32 *)(base + 0x920);
                    cb = cd >> 16;
                    cg = (cd >> 8) & 0xFF;
                    cr = cd & 0xFF;
                    cb = (cb * flag) >> 8;
                    cg = (cg * flag) >> 8;
                    cr = (cr * flag) >> 8;
                    Fx_DrawGlowRing((s32 *)((u8 *)o + 0x14),
                                    (cb << 16) | (cg << 8) | cr,
                                    0x10, 0x32, 0x64);
                }
                pp++;
            }
        }
    }
    if (fire != 0) {
        if (Math_RandRange(0, 3) == 0) {
            u32 best = 0x80000000;
            sinv = -1;
            i = 0;
            for (; i < 6; i++) {
                o = D_8011FDA0[i];
                if (o != 0) {
                    u32 dist;
                    Obj *pl = D_80115ED4;
                    d[0] = pl->x - D_8011FDA0[i]->x;
                    d[1] = pl->y - D_8011FDA0[i]->y;
                    d[2] = pl->z - D_8011FDA0[i]->z;
                    dist = Math_ApproxDistance3(d[0], d[1], d[2]);
                    if (dist < best) {
                        best = dist;
                        sinv = i;
                    }
                }
            }
            if (sinv != -1) {
                Turret_FireLeadShotAtPlayer(D_8011FDA0[sinv], &local, 0, 0x38270);
            }
        }
    }
    if (Borg_AnyRingPodAlive() == 0) {
        return 1;
    }
    return ret;
}
