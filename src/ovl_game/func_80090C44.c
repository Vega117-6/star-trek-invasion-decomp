/** Fx_UpdateSpriteBurst @ 0x80090C44 (GAME.OVL) [confirmed]
 * Verified: for each block, while +0x24>0 and live < 35, with 75% probability (Rand(0,100)<=0x4A) activates one
 * particle per frame (life Rand(10,45), growth Rand(50,500), brightness Rand(0x30,0x70), speed
 * Rand(-2000,2000)/life per axis, random angle); each live particle projected with RotTransPers after 16-bit
 * normalization (shift on max) and, if z>0x19, drawn as POLY_FT4 (code 0x2C|2 = 0x2E, tag 9 words, prim 0x28
 * bytes) with Gfx_AddPrimByDepth, side = size*DAT_8005C370>>2 / z, angles perturbed with
 * rsin/rcos(DAT_800569BC+angle)*15/20, color = brightness<<8 (G channel only, green; scaled by life/16 in the
 * last 16 frames); if the viewport ship (DAT_80058C98+4) is within 3000 of the block:
 * Ship_ApplyDamage(ship,0,block,vector,0x10,0x10,2), Snd_Play(0,0xF), Cam_StartShake(2,10) (viewport ship only,
 * every frame). Frees the block when timer is 0 and none alive. Note: the decompilation adds the same velocity
 * [+0x20] to Y and Z, possibly an artifact.
 */
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 vx, vy;
} DVECTOR;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    s32 prevX, prevY, prevZ;
} Ship;

typedef struct {
    u8 pad0[4];
    Ship *ship;
    s32 x, y, z;
} Camera;

typedef struct {
    s16 alive;
    s16 bright;
    s16 size;
    s16 grow;
    s16 life;
    s16 padA;
    s32 x, y, z;
    s32 pad18;
    s32 vx, vy, vz;
    s32 pad28;
    s16 rot;
    s16 pad2E;
} Spark;

typedef struct Burst {
    s32 x, y, z;
    u8 padC[8];
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 uv3;
    s16 count;
    s16 active;
    s16 spawnLeft;
    s16 pad26;
    Spark sparks[35];
    u8 pad6B8[0x20];
    struct Burst *next;
} Burst;

typedef struct {
    u8 pad0[0x54];
    Burst *bursts;
} BurstOwner;

extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern Camera *g_CurrentCamera;
typedef struct { Camera *p; } CamBox;
typedef struct {
    PolyFT4 *prim;
} PrimBuffer;
extern PrimBuffer D_80056B18;
extern s16 D_8005C370;
extern s32 g_FrameCounter;
extern Ship *g_PlayerShips;
extern s32 g_RandomSeed;

void SetRotMatrix(s32 *m);
void SetTransMatrix(s32 *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
s32 Math_RandRange(s32 lo, s32 hi);
s32 rsin(s32 a);
s32 rcos(s32 a);
void Gfx_AddPrimByDepth(s32 z, void *prim);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
void Ship_ApplyDamage(Ship *ship, s32 a, Burst *src, VECTOR *dir, s32 b, s32 c, s32 d);
void Snd_Play(s32 a, s32 id);
void Cam_StartShake(s32 a, s32 b);
void Mem_Free(void *p);

void Fx_UpdateSpriteBurst(BurstOwner *owner)
{
    VECTOR d;
    SVECTOR sv;
    DVECTOR sxy;
    VECTOR dir;
    s32 p;
    s32 flag;
    Burst *prev;
    Burst **link;
    Burst *b;
    Burst *next;
    Spark *s;
    PolyFT4 *prim;
    s32 i;
    s32 shift;
    s32 bits;
    s32 z;
    s32 k;
    s32 h;
    s32 x0, y0, x1, y1;
    s32 sn, cs;
    s32 c;
    s32 seed;
    Ship *ship;
    s32 *mt;
    s32 *mat;

    mt = D_8005B414;
    mat = mt - 5;
    mt[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    b = owner->bursts;
    link = &owner->bursts;
    prev = 0;
    while (b != 0) {
        if (b->spawnLeft != 0 && b->active < b->count && Math_RandRange(0, 100) < 75) {
            for (i = 0; i < b->count; i++) {
                s = &b->sparks[i];
                if (s->alive == 0) {
                    goto spawn;
                }
            }
        }
    update:
        for (i = 0; i < b->count; i++) {
            s = &b->sparks[i];
            if (s->alive == 0) {
                continue;
            }
            shift = 0;
            s->x += s->vx;
            s->y += s->vy;
            s->z += s->vy;
            d.vx = b->x + s->x - ((CamBox *)&g_CurrentCamera)->p->x;
            d.vy = b->y + s->y - g_CurrentCamera->y;
            d.vz = b->z + s->z - g_CurrentCamera->z;
            bits = __builtin_abs(d.vx) | __builtin_abs(d.vy) | __builtin_abs(d.vz);
            for (bits >>= 14; bits != 0; bits >>= 1) {
                shift++;
            }
            sv.vx = d.vx >> shift;
            sv.vy = d.vy >> shift;
            sv.vz = d.vz >> shift;
            z = RotTransPers(&sv, &sxy, &p, &flag) << (shift + 2);
            if (z >= 0x1A && !(flag & 0xFFFF0000)) {
                prim = D_80056B18.prim;
                D_80056B18.prim = prim + 1;
                prim->uv0 = b->uv0;
                prim->uv1 = b->uv1;
                prim->uv2 = b->uv2;
                prim->uv3 = b->uv3;
                prim->clut = b->clut;
                prim->tpage = b->tpage;
                k = (s->size * D_8005C370) >> 2;
                h = k / z;
                x0 = sxy.vx - h;
                y0 = sxy.vy - (h >> 1);
                x1 = sxy.vx + h;
                y1 = sxy.vy + (h >> 1);
                sn = rsin(g_FrameCounter + s->rot);
                k = 15;
                cs = rcos(g_FrameCounter + s->rot);
                x0 += ((cs * k) >> 12) - ((sn * k) >> 12);
                y0 += ((sn * k) >> 13) + ((cs * k) >> 13);
                prim->x0 = x0;
                prim->y0 = y0;
                prim->y1 = y0;
                prim->x2 = x0;
                k = 20;
                x1 += ((cs * k) >> 12) - ((sn * k) >> 12);
                y1 += ((sn * k) >> 13) + ((cs * k) >> 13);
                prim->x1 = x1;
                prim->y2 = y1;
                prim->x3 = x1;
                prim->y3 = y1;
                if (s->life > 16) {
                    c = s->bright;
                } else {
                    c = (s->bright * s->life) >> 4;
                }
                *(s32 *)&prim->r0 = c << 8;
                prim->len = 9;
                prim->code = 0x2E;
                Gfx_AddPrimByDepth(z, prim);
            }
            s->size += s->grow;
            if (--s->life <= 0) {
                s->alive = 0;
                b->active--;
            }
        }
        ship = g_CurrentCamera->ship;
        if (Math_ApproxDistance3(ship->x - b->x, ship->y - b->y, ship->z - b->z) < 3000) {
            dir.vx = g_PlayerShips->x - g_PlayerShips->prevX;
            dir.vy = g_PlayerShips->y - g_PlayerShips->prevY;
            dir.vz = g_PlayerShips->z - g_PlayerShips->prevZ;
            Ship_ApplyDamage(g_CurrentCamera->ship, 0, b, &dir, 16, 16, 2);
            Snd_Play(0, 15);
            Cam_StartShake(2, 10);
        }
        if (b->spawnLeft != 0) {
            b->spawnLeft--;
            prev = b;
            b = b->next;
            continue;
        spawn:
            s->size = 0;
            s->grow = Math_RandRange(50, 500);
            s->life = Math_RandRange(10, 45);
            s->vx = Math_RandRange(-2000, 2000) / s->life;
            s->vy = Math_RandRange(-2000, 2000) / s->life;
            s->vz = Math_RandRange(-2000, 2000) / s->life;
            s->x = 0;
            s->y = 0;
            s->z = 0;
            s->bright = Math_RandRange(0x30, 0x70);
            s->alive = 1;
            seed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
            s->rot = seed & 0xFFF;
            g_RandomSeed = seed;
            b->active++;
            goto update;
        }
        if (b->active == 0) {
            next = b->next;
            if (prev != 0) {
                prev->next = next;
            } else {
                *link = next;
            }
            Mem_Free(b);
            b = next;
        } else {
            prev = b;
            b = b->next;
        }
    }
}
