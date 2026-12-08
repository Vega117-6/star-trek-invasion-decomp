#include "common.h"
/** Fx_SpawnShipExplosion @ 0x80109EA4 (GAME.OVL) [confirmed]
 * Param = object (int* obj: position +0x14, matrix +0x10C, model index short +0x160, scale char +0xD). Fills
 * DAT_8011A088 explosions (default 2; halved if >=1 when 0x8011E104/0x8011E0E0 != 0; reset to 2 at function
 * end), each in the slot with minimum life among the 7 of 0x80121174: +0 life 0x1E, +4 position, +0x14 velocity
 * = random normalized direction * (i*30) (+ object velocity*0x100 if obj+0xC == 0), +0x24 color (0x8011A064,
 * 0x8011A068 if UsesAltExplosionColor, 0x8011A06C if 0x8011A060 != 0), +0x28 copy of matrix obj+0x10C (0x20
 * bytes), +0x4C..0x50 three random angles +-50, +0x52 scale exponent from obj+0xD, +0x54 mode = 2 (first 2
 * sprites doubled), +0x58 object, +0x5C group (Fx_AcquireSortGroup). The 5 sprites have random offsets scaled by
 * model size (shorts at 0x8005C9D4/D6/D8 + model*0x64). Then (if 0x8011A08C == 0) Fx_SpawnDebrisPieces
 * (Rand(0,6) if camera farther than 19999 and without reduction flag, otherwise Rand(0,3)), Fx_SpawnSparks
 * (Rand(2,5) or Rand(1,2)) and, if 0x8011A084 != 0, Fx_SpawnShockwave(obj,0x404040,0); finally 0x80115EE4/E8 =
 * 0xA0A0A0 and 0x8011A084 = 1. Callers: Ship_OnDestroyed, Spine_OnTurretDestroyed,
 * BorgTube_OnElementShipDestroyed, Debris_ExplodeChunk, Debris_UpdateFlyingChunk, Fx_SpawnDetonationFlash,
 * Fx_SpawnShipBreakup.
 */

typedef struct Vec4 {
    s32 a[4];
} Vec4;

typedef struct Mat8 {
    s32 a[8];
} Mat8;

typedef struct CamPos {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
} CamPos;

typedef struct ShipDef {
    u8 pad0[0x26];
    u8 x26;
} ShipDef;

typedef struct Ship {
    ShipDef *def;
    u8 pad0[8];
    s8 x0C;
    u8 x0D;
    u8 pad1[6];
    s32 p[3];
    s32 q[3];
    u8 pad2[0x100 - 0x2C];
    s32 flags;
    s32 flags2;
    u8 pad3[4];
    Mat8 mat;
    u8 pad4[0x160 - 0x12C];
    s16 idx;
} Ship;

typedef struct Piece {
    s16 x;
    s16 y;
    s16 z;
    s16 hx;
    s16 hy;
    s16 hz;
    s16 w0;
    s16 w1;
} Piece;

typedef struct Explosion {
    s16 life;
    s16 count;
    s32 pos[4];
    s32 vel[3];
    s32 pad20;
    s32 color;
    Mat8 mat;
    Piece *pieces;
    s16 x4C;
    s16 x4E;
    s16 x50;
    s16 x52;
    s16 x54;
    s16 pad56;
    Ship *owner;
    void *group;
} Explosion;

extern CamPos *D_80058C98;
extern s32 D_8005C478;
extern s32 D_8005C470;
extern u8 D_8005C9B0[];
extern s32 D_8011E104;
extern s32 D_8011E0E0;
extern s32 D_8011A080;
extern s32 D_8011A07C;
extern s32 D_8011A08C;
extern s32 D_8011A084;
extern s32 D_8011A088;
extern s32 D_80115EE4;
extern s32 D_80115EE8;
extern Explosion *D_80121174;
extern s32 D_8011A060;
extern s32 D_8011A064;
extern s32 D_8011A068;
extern s32 D_8011A06C;

s32 Math_VectorLength(s32 *v);
s32 Math_RandRange(s32 lo, s32 hi);
s32 Fx_UsesAltExplosionColor(Ship *ship);
void Fx_SpawnDebrisPieces(Ship *ship, s16 n, s32 *pos, s16 level);
void Fx_SpawnSparks(Ship *ship, s32 n);
void Fx_SpawnShockwave(Ship *ship, s32 color, s32 arg);
void *Fx_AcquireSortGroup(Ship *ship);
void Math_NormalizeVector(s32 *in, s32 *out);

void Fx_SpawnShipExplosion(Ship *ship) {
    s32 vec[3];
    s16 nearA;
    s16 nearB;
    s16 far;
    s16 *params;
    s16 level;
    s32 flagA;
    s16 n;
    s32 n2;
    s16 i;
    s16 j;
    s32 speed;
    s32 minLife;
    Explosion *slot;
    Explosion *e;
    Piece *pc;

    nearB = D_8005C478 < 0x190;
    nearA = D_8005C470 < 0x190;
    params = (s16 *)(D_8005C9B0 + ship->idx * 0x64);
    vec[0] = ship->p[0] - D_80058C98->x;
    vec[1] = ship->p[1] - D_80058C98->y;
    vec[2] = ship->p[2] - D_80058C98->z;
    far = Math_VectorLength(vec) < 0x4E20;
    if ((ship->flags & 0x800) || (ship->flags2 & 0x80000)) {
        level = (s8)ship->x0D - 2;
        goto done;
    }
    if (ship->flags < 0) {
        level = (s8)ship->x0D - 1;
        goto done;
    }
    if (ship->def != 0 && ship->def->x26 != 0) {
        level = (s8)ship->x0D - 1;
    } else {
        if (Fx_UsesAltExplosionColor(ship) && (s8)ship->x0D == 1) {
            level = 0;
        } else {
            level = (s8)ship->x0D;
        }
    }
    flagA = D_8011E104;
    if (flagA != 0) {
        level = level - 1;
    }
    if (nearA == 0) goto elseBranch;
    if (nearB == 0) goto elseBranch;
    if (far != 0) goto elseBranch;
    if (flagA != 0) goto elseBranch;
    if (D_8011E0E0 != 0) goto elseBranch;
    {
        D_8011A080 = D_8011A080 + 1;
        if (D_8011A08C == 0) {
            Fx_SpawnDebrisPieces(ship, Math_RandRange(0, 6), ship->p, level);
        }
        n2 = Math_RandRange(2, 5);
    }
    goto joinSparks;
elseBranch:
    {
        D_8011A07C = D_8011A07C + 1;
        if (D_8011A08C == 0) {
            Fx_SpawnDebrisPieces(ship, Math_RandRange(0, 3), ship->p, level);
        }
        n2 = Math_RandRange(1, 2);
    }
joinSparks:
    Fx_SpawnSparks(ship, n2);
    if (D_8011A084 != 0) {
        Fx_SpawnShockwave(ship, 0x404040, 0);
    }
done:
    D_8011A08C = 0;
    if (D_8011E104 != 0 || D_8011E0E0 != 0) {
        D_8011A088 = D_8011A088 >> 1;
        if (D_8011A088 <= 0) {
            D_8011A088 = 1;
        }
    }
    for (i = 0; i < D_8011A088; i++) {
        s16 best;
        best = 0x1F;
        slot = 0;
        for (j = 0; j < 7; j++) {
            e = (Explosion *)((s32)j * 0x60 + (s32)D_80121174);
            if (e->life < best) {
                best = e->life;
                slot = e;
            }
        }
        slot->x54 = 2;
        slot->group = Fx_AcquireSortGroup(ship);
        slot->life = 0x1E;
        *(Vec4 *)slot->pos = *(Vec4 *)ship->p;
        speed = i * 15;
        slot->vel[0] = Math_RandRange(-0x1000, 0x1000);
        slot->vel[1] = Math_RandRange(-0x1000, 0x1000);
        slot->vel[2] = Math_RandRange(-0x1000, 0x1000);
        Math_NormalizeVector(slot->vel, slot->vel);
        speed = speed * 2;
        slot->vel[0] = (slot->vel[0] * (s16)speed) >> 4;
        slot->vel[1] = (slot->vel[1] * (s16)speed) >> 4;
        slot->vel[2] = (slot->vel[2] * (s16)speed) >> 4;
        if (ship->x0C == 0) {
            slot->vel[0] += (ship->p[0] - ship->q[0]) << 8;
            slot->vel[1] += (ship->p[1] - ship->q[1]) << 8;
            slot->vel[2] += (ship->p[2] - ship->q[2]) << 8;
        }
        slot->x52 = level;
        slot->mat = ship->mat;
        slot->x4C = Math_RandRange(-0x32, 0x32);
        slot->x4E = Math_RandRange(-0x32, 0x32);
        slot->x50 = Math_RandRange(-0x32, 0x32);
        slot->owner = ship;
        if (D_8011A060 != 0) {
            slot->color = D_8011A06C;
        } else if (Fx_UsesAltExplosionColor(ship)) {
            slot->color = D_8011A068;
        } else {
            slot->color = D_8011A064;
        }
        pc = slot->pieces;
        for (j = 0; j < slot->count;) {
            vec[0] = Math_RandRange(-0x1000, 0x1000);
            vec[1] = Math_RandRange(-0x1000, 0x1000);
            vec[2] = Math_RandRange(-0x1000, 0x1000);
            Math_NormalizeVector(vec, vec);
            vec[0] = (vec[0] * params[0x24 / 2]) >> 12;
            vec[1] = (vec[1] * params[0x26 / 2]) >> 12;
            vec[2] = (vec[2] * params[0x28 / 2]) >> 12;
            pc->x = vec[0];
            pc->y = vec[1];
            pc->z = vec[2];
            pc->hx = (s16)pc->x >> 1;
            pc->hy = (s16)pc->y >> 1;
            pc->hz = (s16)pc->z >> 1;
            pc->w0 = Math_RandRange(0, 0xFFF);
            n2 = Math_RandRange(-0x10, 0x10);
            j++;
            pc->w1 = n2;
            pc++;
        }
    }
    D_80115EE4 = 0xA0A0A0;
    D_80115EE8 = 0xA0A0A0;
    D_8011A088 = 2;
    D_8011A084 = 1;
}
