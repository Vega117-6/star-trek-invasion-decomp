/** Fx_SpawnModelBreakup @ 0x80110624 (GAME.OVL) [confirmed]
 * Renamed: the only callers (jal in GAME.OVL) are Asteroid_OnDestroyed (0x800C5C84) and Asteroid_OnHit
 * (0x800C66B0), not ships. Param (pos*, matrix, model index, scale shift, object or NULL, reference pos*).
 * Splits the model into 12 debris in the ring of 36 (0x801206F0): table 0x8011A090, 12 entries of 8 bytes (x,y,z
 * short + flag; the first 8 are the vertices of a cube +-0x800 with flag 1, then (0xBB8,0,0,3), (0,0xBB8,0,2),
 * (0,0,0xBB8,3), (-0xBB8,0,0,3)), offset = model dimensions (0x8005C9D4 + model*0x64) * entry >> (12 - shift)
 * rotated with the matrix; with flag 1 copies the object's matrix, otherwise random orientation; life 0x78,
 * +0x2C = shift - flag, factor +0x32 = Rand(2000,0x1068), ambient color from obj+0xC2/C4/C6 if obj+0xC0 != 0,
 * velocity = direction (debris - reference pos) + noise +-3000, normalized, *1000>>12. Then: without object
 * 0x8011A060 = 1 and Fx_SpawnExplosionAt(0,pos,shift-1); with object obj+0xD -= 2, 0x8011A08C = 1, 0x8011A084 =
 * 0, 0x8011A060 = 1, Fx_SpawnShipExplosion(obj), restore and flash Fx_AddScreenFlash(0x60,0x60,0x60). Finally
 * Snd_PlayExplosion(pos, shift).
 */
#include "common.h"

typedef struct BreakupPiece {
    s16 m[9];
    s16 pad12;
    s32 pos[3];
    s32 vel[3];
    s16 life;
    s16 model;
    s16 timer;
    s16 spin;
    u8 color[4];
} BreakupPiece;

typedef struct ObjColor {
    u8 pad[0xC0];
    s16 hasColor;
    u16 r;
    u16 g;
    u16 b;
} ObjColor;

typedef struct ShipObj {
    ObjColor *color;
    u8 pad[9];
    u8 flag;
} ShipObj;

extern s16 D_8011A090[];
extern s32 D_801206F0;
extern BreakupPiece D_80120980[];
extern u8 D_8005C9B0[];
extern s32 g_RandomSeed;
extern s32 D_8011A08C;
extern s32 D_8011A084;
extern s32 D_8011A060;

void Math_CopyMatrixRot(void *src, void *dst);
void Math_SetIdentityMatrix(void *m);
void Math_RotateMatrixYXZ(void *m, s32 a, s32 b, s32 c);
void ApplyMatrixLV(void *m, s32 *in, s32 *out);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_OrthonormalizeMatrix(void *m);
void Math_NormalizeVector(s32 *in, s32 *out);
void Fx_SpawnShipExplosion(ShipObj *obj);
void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
void Fx_SpawnExplosionAt(void *obj, s32 *pos, s32 size);
void Snd_PlayExplosion(s32 *pos, s32 size);

void Fx_SpawnModelBreakup(s32 *pos, void *mat, s16 modelIdx, s16 shift, ShipObj *ship, s32 *origin)
{
    s32 i;
    s32 sh, s, k;
    s16 *offs;
    s16 *flagp;
    u8 *model;
    BreakupPiece *p;
    s32 tmp[3];
    s32 seed, a, b, c, cur;

    model = D_8005C9B0 + modelIdx * 100;
    k = 12;
    i = 0;
    offs = D_8011A090;
    flagp = offs + 3;
    do {
        cur = D_801206F0;
        D_801206F0 = (cur + 1) % 36;
        p = &D_80120980[cur];
        if (ship != 0 && ship->color != 0 && ship->color->hasColor != 0) {
            p->color[0] = ship->color->r;
            p->color[1] = ship->color->g;
            p->color[2] = ship->color->b;
        } else {
            *(s32 *)p->color = 0;
        }
        p->model = modelIdx;
        if (flagp[0] == 1) {
            Math_CopyMatrixRot(mat, p);
        } else {
            Math_SetIdentityMatrix(p);
            seed = g_RandomSeed;
            a = (-seed >> 3) ^ (seed << 5);
            b = (-a >> 3) ^ (a << 5);
            c = (-b >> 3) ^ (b << 5);
            g_RandomSeed = c;
            Math_RotateMatrixYXZ(p, a & 0xFFF, b & 0xFFF, c & 0xFFF);
        }
        sh = shift;
        s = k - sh;
        tmp[0] = (*(s16 *)(model + 0x24) * offs[0]) >> s;
        tmp[1] = (*(s16 *)(model + 0x26) * flagp[-2]) >> s;
        tmp[2] = (*(s16 *)(model + 0x28) * flagp[-1]) >> s;
        ApplyMatrixLV(mat, tmp, tmp);
        p->pos[0] = pos[0] + tmp[0];
        p->pos[1] = pos[1] + tmp[1];
        p->pos[2] = pos[2] + tmp[2];
        p->life = shift - flagp[0];
        p->timer = 0x78;
        p->spin = Math_RandRange(0x7D0, 0x1068);
        Math_OrthonormalizeMatrix(p);
        p->m[0] = (p->m[0] * p->spin) >> 12;
        p->m[1] = (p->m[1] * p->spin) >> 12;
        p->m[2] = (p->m[2] * p->spin) >> 12;
        p->m[3] = (p->m[3] * p->spin) >> 12;
        p->m[4] = (p->m[4] * p->spin) >> 12;
        p->m[5] = (p->m[5] * p->spin) >> 12;
        p->m[6] = (p->m[6] * p->spin) >> 12;
        p->m[7] = (p->m[7] * p->spin) >> 12;
        p->m[8] = (p->m[8] * p->spin) >> 12;
        p->vel[0] = p->pos[0] - origin[0];
        p->vel[1] = p->pos[1] - origin[1];
        p->vel[2] = p->pos[2] - origin[2];
        Math_NormalizeVector(p->vel, p->vel);
        p->vel[0] += Math_RandRange(-0xBB8, 0xBB8);
        p->vel[1] += Math_RandRange(-0xBB8, 0xBB8);
        p->vel[2] += Math_RandRange(-0xBB8, 0xBB8);
        Math_NormalizeVector(p->vel, p->vel);
        i++;
        offs += 4;
        p->vel[0] = (p->vel[0] * 1000) >> 12;
        p->vel[1] = (p->vel[1] * 1000) >> 12;
        p->vel[2] = (p->vel[2] * 1000) >> 12;
        flagp += 4;
    } while (i < 12);

    if (ship != 0) {
        ship->flag -= 2;
        D_8011A08C = 1;
        D_8011A084 = 0;
        D_8011A060 = 1;
        Fx_SpawnShipExplosion(ship);
        D_8011A060 = 0;
        ship->flag += 2;
        Fx_AddScreenFlash(0x60, 0x60, 0x60);
    } else {
        D_8011A060 = 1;
        Fx_SpawnExplosionAt(0, pos, sh - 1);
        D_8011A060 = 0;
    }
    Snd_PlayExplosion(pos, shift);
}
