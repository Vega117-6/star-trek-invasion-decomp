/** Fx_SpawnHitBurst @ 0x8010FBA8 (GAME.OVL) [confirmed]
 * Param (ship, pos*, color). Sole caller Ship_ApplyDamage (0x800BB050). If DAT_80059068 < 0x51 and none of the
 * last 3 ring elements (index-1..-3) is on the same ship with life >= 8: writes +0 object, +4 local offset =
 * (pos - obj+0x14) with ApplyTransposeMatrixLV(obj+0x10C), +0x14 life 0xF, and 3 groups of 0xC bytes at +0x18: 3
 * short angles Rand(k*0x555,(k+1)*0x555), angular speed Rand(-100,-50) for even groups and Rand(50,100) for odd
 * (+0x1E), color (+0x20) with high byte 0x32. So there are 9 triangles per element, not 3.
 */
#include "common.h"

typedef struct HitBurstPart {
    s16 v[3];
    s16 w;
    s32 color;
} HitBurstPart;

typedef struct HitBurst {
    u8 *owner;
    s32 pos[3];
    s32 pad10;
    s32 life;
    HitBurstPart parts[3];
} HitBurst;

extern s16 D_80059066[];
extern s32 D_80121160;
extern HitBurst *D_8012116C;
void ApplyTransposeMatrixLV(void *m, void *in, void *out, void *x);
s32 Math_RandRange(s32 a, s32 b);

void Fx_SpawnHitBurst(u8 *ship, s32 *pos, s32 color) {
    HitBurst *e;
    HitBurst *t;
    s32 next;
    s32 q;
    s32 k;
    HitBurstPart *p;
    s32 idx;
    s16 *v;
    s32 i;
    s32 j;
    s32 a;
    s32 b;

    if (*(s32 *)&D_80059066[1] < 0x51) {
        idx = D_80121160;
        k = (idx + 15) % 16;
        t = (HitBurst *)(k * sizeof(HitBurst) + (u32)D_8012116C);
        if (t->owner == ship && t->life >= 8) {
            return;
        }
        k = (idx + 14) % 16;
        t = (HitBurst *)(k * sizeof(HitBurst) + (u32)D_8012116C);
        if (t->owner == ship && t->life >= 8) {
            return;
        }
        k = (idx + 13) % 16;
        t = (HitBurst *)(k * sizeof(HitBurst) + (u32)D_8012116C);
        if (t->owner == ship && t->life >= 8) {
            return;
        }
        e = &D_8012116C[idx];
        next = idx + 1;
        q = next / 16;
        e->owner = ship;
        e->pos[0] = pos[0] - *(s32 *)(ship + 0x14);
        e->pos[1] = pos[1] - *(s32 *)(ship + 0x18);
        e->pos[2] = pos[2] - *(s32 *)(ship + 0x1C);
        D_80121160 = next - q * 16;
        ApplyTransposeMatrixLV(ship + 0x10C, e->pos, e->pos, ship);
        e->life = 15;
        i = 0;
        p = e->parts;
        while (i < 3) {
            if (i & 1) {
                p->w = Math_RandRange(50, 100);
            } else {
                p->w = Math_RandRange(-100, -50);
            }
            j = 0;
            v = p->v;
            a = 0;
            while (j < 3) {
                b = a + 0x555;
                *v = Math_RandRange(a, b);
                j++;
                v++;
                a = b;
            }
            p->color = color;
            ((u8 *)&p->color)[3] = 0x32;
            i++;
            p++;
        }
    }
}
