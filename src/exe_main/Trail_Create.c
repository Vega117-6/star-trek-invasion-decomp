/** Trail_Create @ 0x80024C98 (SLUS_009.24) [confirmed]
 * creates a trail: Mem_Alloc(n*0x20+0x2C); 0x2C header (circular buffer +0, offsets +4/+6/+8 with flag +0x26,
 * counter +0xC, head +0xE, capacity +0x16, colour +0x18..0x1A, per-point fade step channel*256/(n-1) at
 * +0x1C/0x1E/0x20, width: param_5 != 0 gives multiplier +0x22 and divisor +0x24=2n, otherwise shift param_6 at
 * +0x14, next +0x28); links it at the tail of the chain obj_dati+0x4C if param_1 != 0; real callers:
 * Ai_OrderSetTrail (min 4 points, shift 8), Proj_FireHomingMissile (14 points, colour 0x2B3E3F, shift 7),
 * Projectile_SpawnTinted (11 points, 17 with one player, colour def+0x78, shift 8).
 */
#include "common.h"

typedef struct TrailOwner {
    u8 pad[0x4C];
    void *trail;
} TrailOwner;

typedef struct Trail {
    u8 *cursor;      /* 0x00 */
    u16 pad04[4];    /* 0x04 */
    s16 f0C, f0E, f10, f12; /* 0x0C */
    s16 f14;
    s16 count;       /* 0x16 */
    u8 r, g, b;      /* 0x18 */
    u8 f1B;
    s16 dr, dg, db;  /* 0x1C */
    s16 f22, f24, f26;
    struct Trail *next; /* 0x28 */
} Trail;

typedef struct Holder { TrailOwner *owner; } Holder;

void *Mem_Alloc(s32);

Trail *Trail_Create(Holder *holder, u16 *pos, s32 count0, s32 color0, s32 life, s32 delay) {
    Trail *t; u16 *q = pos; s32 count = count0; s32 color = color0;
    Trail *p;
    TrailOwner *o;

    t = Mem_Alloc((count << 5) + 0x2C);
    t->next = 0;
    if (holder != 0) {
        o = holder->owner;
        p = o->trail;
        if (p == 0) {
            o->trail = t;
        } else {
            while (p->next != 0) { p = p->next; }
            p->next = t;
        }
    }
    t->f1B = 0;
    if (life != 0) {
        t->f22 = life;
        t->f24 = count * 2;
        t->f14 = 0;
    } else {
        t->f22 = 0;
        t->f24 = 0;
        t->f14 = delay;
    }
    t->r = color;
    t->g = color >> 8;
    t->b = color >> 16;
    t->cursor = (u8 *)t;
    t->count = count;
    t->f0C = 0;
    t->f0E = 0;
    t->f10 = 0;
    t->f12 = 0;
    t->cursor = t->cursor + 0x2C;
    t->dr = (t->r << 8) / (count - 1);
    t->dg = (t->g << 8) / (count - 1);
    t->db = (t->b << 8) / (count - 1);
    if (q != 0) {
        t->pad04[0] = q[0];
        t->pad04[1] = q[1];
        t->pad04[2] = q[2]; t->f26 = 1;
    } else {
        t->f26 = 0;
    }
    return t;
}
