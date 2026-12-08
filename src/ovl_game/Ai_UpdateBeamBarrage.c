#include "common.h"
/** Ai_UpdateBeamBarrage @ 0x800A9408 (GAME.OVL) [confirmed]
 * Update of order 13: alternates a pause (obj+0xB8, then obj+0x54 + rand*obj+0x60) and bursts of obj+0x6C shots
 * every ~15..30 frames; at each shot a hull point (Ship_GetHullPointToward) and, if distance < 300000,
 * Beam_FireBetweenShips with duration 3 (0x1E in mode 1) and damage from the target ship +0xCA; closes after
 * obj+0x58 bursts or if a ship dies.
 */

typedef struct ShipDef { u8 pad[0xCA]; s16 beamId; } ShipDef;
typedef struct Ship {
    ShipDef *def;
    u8 pad04[8];
    s8 alive;
    s8 scale;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0xDC];
    u32 flags;
    u8 pad100[0xC];
    u8 m[0x54];
    s16 type;
} Ship;
typedef struct AiBeamCfg { s32 interval; s32 remaining; s32 range; s32 spread; s32 mode; } AiBeamCfg;
typedef struct Ai {
    u8 pad00[0x4C];
    void (*onDone)(struct Ai *);
    u8 pad50[0x14];
    s32 mode;
    s32 state;
    s32 count;
    s32 timer;
    u8 pad74[0x44];
    s32 beamTimer;
    u8 padBC[0x14];
    Ship *from;
    u32 padD4;
    Ship *to;
} Ai;
typedef struct ShipTypeInfo { s32 *data; u8 pad[96]; } ShipTypeInfo;

extern ShipTypeInfo D_8005C9C4[];
extern s32 D_8005695C;
s32 Math_RandRange(s32 lo, s32 hi);
s32 rand(void);
void Ship_GetHullPointToward(Ship *ship, s32 *pt, s32 *out, s32 a, s32 b);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 Ship_GetDistance(Ship *a, Ship *b);
void Beam_FireBetweenShips(Ship *a, Ship *b, s32 *pa, s32 *pb, s32 c, s32 d, s32 e, s32 f, s32 g);

void Ai_UpdateBeamBarrage(Ai *ai) {
    Ship *from;
    Ship *to;
    AiBeamCfg *cfg;
    s32 fire;
    s32 newBurst;
    s32 pa[3];
    s32 pb[3];
    s32 sc[3];
    s32 r;
    s32 x;
    s32 *info;
    s32 w;
    s32 t;

    from = ai->from;
    fire = 0;
    to = ai->to;
    newBurst = 0;
    if (from->alive == 0 || to->alive == 0) {
        goto callback;
    }
    cfg = (AiBeamCfg *)((u8 *)ai + 0x54);
    if (ai->state == 1) {
        ai->timer--;
        if (ai->timer <= 0) {
            fire = 1;
            ai->count--;
            if (ai->count <= 0) {
                ai->state = 0;
                ai->count = Math_RandRange(1, 4);
                newBurst = 1;
            }
            t = D_8005695C;
            x = ((-t) >> 3) ^ (t << 5);
            D_8005695C = x;
            ai->timer = (x & 0xF) + 0xF;
        }
    } else {
        ai->beamTimer--;
        if (ai->beamTimer <= 0) {
            fire = 1;
            if (ai->mode == fire) {
                newBurst = 1;
            } else {
                ai->state = fire;
            }
        }
    }
    if (fire == 0) {
        return;
    }
    info = D_8005C9C4[from->type].data;
    if (from->scale >= 0) {
        sc[0] = info[2] << from->scale;
        sc[1] = info[3] << from->scale;
        sc[2] = info[4] << from->scale;
    } else {
        sc[0] = info[2] >> -from->scale;
        sc[1] = info[3] >> -from->scale;
        sc[2] = info[4] >> -from->scale;
    }
    if (from->flags & 0x100) {
        Ship_GetHullPointToward(from, to->pos, pa, 0, 0);
        ApplyTransposeMatrixLV(from->m, pa, pa);
    } else {
        pa[2] = 1;
        pa[1] = 1;
        pa[0] = 1;
    }
    pa[0] += sc[0];
    pa[1] += sc[1];
    pa[2] += sc[2];
    if (to->flags & 0x100) {
        r = Math_RandRange(-3, 3);
        Ship_GetHullPointToward(to, from->pos, pb, r, Math_RandRange(-3, 3));
        ApplyTransposeMatrixLV(to->m, pb, pb);
    } else {
        pb[2] = 1;
        pb[1] = 1;
        pb[0] = 1;
    }
    if (Ship_GetDistance(from, to) <= 0x493DF) {
        w = 3;
        if (cfg->mode == 1) {
            w = 30;
        }
        Beam_FireBetweenShips(from, to, pa, pb, w, cfg->range, to->def->beamId, to->def->beamId, -1);
    }
    if (newBurst) {
        ai->beamTimer = cfg->interval;
        x = (rand() & 0xE) * cfg->spread;
        t = ai->beamTimer;
        t += x;
        ai->beamTimer = t;
        if (cfg->remaining != 0) {
            cfg->remaining--;
            if (cfg->remaining <= 0) {
callback:
                ai->onDone(ai);
            }
        }
    }
}
