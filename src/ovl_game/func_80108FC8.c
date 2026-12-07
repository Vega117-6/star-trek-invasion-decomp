/** Borg_SpawnRingPods @ 0x80108FC8 (GAME.OVL) [confirmed]
 * Zeroes 8011FDA0/80120614, creates 6 Ship_Create of model +0x618 ('BGTUCD') with shields and hull 150
 * (+0x38/+0x3C), +0x50=OnRingPodDestroyed, +0x54=index, Fx_InitShipArcs, 801206BA=2 and Borg_InitWavePhase; sole
 * caller StartCoreBattle.
 */
#include "common.h"

typedef struct Parts {
    s32 hp;
    u8 pad[4];
    s16 a[8];
    s16 b[8];
} Parts;

typedef struct Ship {
    Parts *parts;
    u8 pad0[0xD - 4];
    s8 shift;
    u8 pad1[0x38 - 0xE];
    s32 f38, f3C;
    void (*cb40)(void);
    u8 pad2[0x50 - 0x44];
    void (*onDestroyed)(void);
    s32 index;
    u8 pad3[0x78 - 0x58];
    s32 f78, f7C;
    u8 pad4[0xF8 - 0x80];
    s32 fF8;
    u32 fFC;
    u32 f100;
} Ship;

typedef struct Game {
    u8 pad0[0x618];
    s32 type;
    s32 shift;
} Game;

extern Game *D_80117144;
extern s32 D_80120614[];
extern s16 D_801206C8[];
extern s16 D_801206B0;
extern s32 D_801206C4;
extern s16 D_801206BA;
typedef struct Row { s16 v; u8 pad[98]; } Row;
extern Row D_8005C9DA[];
extern void Callback_Nop(void);
extern void Borg_OnRingPodDestroyed(void);
extern void Borg_InitWavePhase(void);
extern Ship *Ship_Create(s32, s32, s32, s32, s32);
extern void Fx_InitShipArcs(Ship *, s32, s32, s32, s32, void *);

void Borg_SpawnRingPods(void) {
    Ship **pods;
    u8 *arcs;
    s32 i, j;
    Ship *ship;
    s16 *base;
    Game *g;
    u32 fa;
    u32 m;
    u32 n;
    u32 t;
    s32 off;
    s32 k96, kBB8, k3E8;

    for (i = 0; i < 6; i++) {
        D_80120614[i] = 0;
        ((s32 *)((u8 *)D_80120614 - 0x874))[i] = 0;
    }
    i = 0;
    k96 = 0x96;
    kBB8 = 0xBB8;
    k3E8 = 0x3E8;
    base = D_801206C8;
    pods = (Ship **)((u8 *)base - 0x928);
    arcs = (u8 *)base - 0x90C;
    off = 0;
    *base = 0;
    D_801206B0 = 0;
    D_801206C4 = 0;
    for (; i < 6; i++) {
        g = D_80117144;
        *(s32 *)((u8 *)D_80120614 + off) = 0;
        ship = Ship_Create(g->type, 0, 0, 0, 1);
        fa = ship->fFC;
        do { } while (0);
        t = ship->f100;
        m = 0x08004080;
        j = 0;
        ship->cb40 = Callback_Nop;
        n = 0x10000;
        ship->index = i;
        ship->f38 = k96;
        ship->f78 = k96;
        ship->f3C = k96;
        ship->f7C = k96;
        do { } while (0);
        ship->f100 = t | 0x2000;
        ship->fFC = fa | n; ship->fFC |= m;
        ship->f100 |= 0x04000000;
        for (; j < 6; j++) {
            ship->parts->a[j] = kBB8;
            ship->parts->b[j] = kBB8;
            ship->parts->hp = k3E8;
        }
        ship->shift = D_80117144->shift;
        ship->onDestroyed = Borg_OnRingPodDestroyed;
        ship->fF8 = D_8005C9DA[D_80117144->type].v;
        if (ship->shift > 0) {
            ship->fF8 = ship->fF8 << ship->shift;
        } else {
            ship->fF8 = ship->fF8 >> -ship->shift;
        }
        *pods = ship;
        Fx_InitShipArcs(*pods, 3, 0x803030, 0x708, 8, arcs);
        pods++;
        arcs += 0x164;
        off += 4;
        m = 0;
        n = 0;
    }
    D_801206BA = 2;
    Borg_InitWavePhase();
}
