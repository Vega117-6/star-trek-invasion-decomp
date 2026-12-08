#include "common.h"
/** Player_CheckFriendlyFire @ 0x800B86B0 (GAME.OVL) [confirmed]
 * Shows with 8008d7d4 the messages 'PILOT, DO NOT TARGET ALLIED VESSELS.' / 'DO NOT TARGET YOUR OWN RACE.'
 * (table 0x8004f6e8, indices 0x7b-0x95) and at the third level calls 800b8a34.
 */

typedef struct Tab { s16 v[8]; } Tab;

typedef struct ShipInfo { u8 pad[0xC8]; s16 slot; } ShipInfo;
typedef struct Ship { ShipInfo *info; } Ship;

typedef struct SlotDef { u8 pad[0x2D]; u8 kind; u8 pad1[0x16]; } SlotDef;

typedef struct Stats {
    u8 pad[0x188];
    u16 dmg[2];
    s32 total0;
    s32 total1;
} Stats;

typedef struct Target {
    Stats *stats;
    u8 pad0[8];
    s8 alive;
    s8 level;
    u8 pad1[0x2A];
    s32 prevA;
    s32 prevB;
    u8 pad2[0xBC];
    u32 flags;
} Target;

typedef struct Weapon { u8 pad[0xC]; s16 a; s16 b; } Weapon;

typedef struct Player {
    u8 pad[0xB6];
    s16 msgTime;
    u8 pad0[0xE0];
    s32 lastTick;
    s16 stage;
    s16 count;
    u8 pad1[0x20];
} Player;

extern Tab D_8006C9F4;
extern SlotDef *g_ShipTypes;
extern Ship *g_PlayerShips;
extern Player D_8005BDA8[];
extern s32 g_FrameCounter;
extern char *D_8004F6E8[];

extern void Voice_Queue(s32 id);
extern void Hud_ShowMessage(char *a, char *b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern void Mission_FailFriendlyFire(Ship *ship, s32 which);

void Player_CheckFriendlyFire(Ship *ship, Target *t, s32 a2, s32 a3, s32 extra, Weapon *w)
{
    Tab tab = D_8006C9F4;
    s32 which;
    s16 side;
    Player *pl;
    s32 total;
    s32 dist;
    s32 pct;
    s16 hit;
    s32 need;
    s16 shown;
    s32 kind;
    s32 amt;

    { SlotDef *st; st = g_ShipTypes; st += ship->info->slot; kind = st->kind; }

    if (kind == 5) {
        which = 1;
    } else if (kind == 2) {
        which = 1;
    } else {
        which = 0;
        need = 0;
    }
    side = ship != g_PlayerShips;
    pl = &D_8005BDA8[side];
    if (t->flags & 0x80000) {
        total = t->stats->total0 + t->stats->total1;
    } else {
        total = w->a + w->b;
    }
    if (total == 0) {
        return;
    }
    dist = (a3 - t->prevB) + (a2 - t->prevA);
    pl->count++;
    if (t->alive != 0 && t->stats != 0) {
        t->stats->dmg[side] += dist;
        amt = (s16)t->stats->dmg[side];
    } else {
        amt = extra + a3 + a2;
    }
    pct = amt * 100 / total;

    hit = 0;
    if (t->prevB <= 0) {
        if (pct >= 0x28) {
            hit = 1;
            pl->count = 10;
            pl->stage = 2;
        }
    }
    need = 10;
    if (t->level <= 0) {
        need = 2;
        kind = 0;
    }
    shown = 0;
    if (g_FrameCounter - pl->lastTick < 0x79) {
        if (hit == 0) {
            return;
        }
    }
    if (pl->count < need) {
        return;
    }

    switch (pl->stage) {
    case 0:
        if (pct >= 0xC) {
            Voice_Queue(0x1F6);
            Hud_ShowMessage(D_8004F6E8[tab.v[which]], D_8004F6E8[tab.v[which + 2]], 2, 0x1E, 0xA0, 2, pl->msgTime);
            shown = 1;
        }
        break;
    case 1:
        if (pct >= 0x1C) {
            Voice_Queue(0x1F6);
            Hud_ShowMessage(D_8004F6E8[tab.v[which + 4]], D_8004F6E8[tab.v[which + 6]], 2, 0x1E, 0xA0, 2, pl->msgTime);
            shown = 1;
        }
        break;
    case 2:
        if (pct >= 0x2D) {
            Mission_FailFriendlyFire(ship, which);
        }
        break;
    }
    if (shown) {
        pl->stage++;
        pl->count = 0;
        pl->lastTick = g_FrameCounter;
    }
}
