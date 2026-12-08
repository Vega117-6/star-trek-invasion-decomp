#include "common.h"
/** Fx_SpawnExplosionAt @ 0x8010A5D8 (GAME.OVL) [confirmed]
 * Param (obj or NULL, pos int*, scale short). Variant of Fx_SpawnShipExplosion with explicit position: if
 * DAT_80059068 < 0x51 generates only 1 explosion (loop runs once) in one slot of 0x80121174: life 0x1E, mode
 * +0x54 = 0, sprites with fixed radius 2000 instead of model size, identity matrix (Math_SetIdentityMatrix) and
 * velocity 0 if obj == NULL, otherwise copies obj+0x10C/0x11C; scale +0x52 = param+1; with obj != 0 also runs
 * Fx_SpawnDebrisPieces (Rand(0,2), or Rand(1,4) if camera far); adds 0x16C to 0x801206E8. Colors as
 * ShipExplosion. The decompiled code shows Fx_AcquireSortGroup() without argument (probably a0 = obj left in
 * register, not verified). 11 callers, including Ship_ApplyDamage (scale -3 and -2), Fx_SpawnShipBreakup,
 * Asteroid_CollideProjectiles, Borg_UpdateCoreExplosions, Player_UpdateDeathSequence.
 */

typedef struct { s32 v[4]; } V4;
typedef struct { s32 v[8]; } M8;
typedef struct ExplPiece {
    s16 m[3];
    s16 half[3];
    s16 spinAngle;
    s16 spinSpeed;
} ExplPiece;

typedef struct Explosion {
    s16 life;
    s16 count;
    s32 pos[4];
    s32 vel[3];
    s32 pad20;
    s32 color;
    s32 mat[8];
    ExplPiece *pieces;
    s16 rot[3];
    s16 size;
    s16 clear54;
    void *owner;
    void *sortGroup;
} Explosion;

typedef struct CamObj {
    s32 pad[2];
    s32 pos[3];
} CamObj;

extern s32 D_8005C478;
extern s32 D_8005C470;
extern s32 D_80059068;
extern CamObj *D_80058C98;
extern s32 D_8011E104;
extern s32 D_8011E0E0;
extern s32 D_8011A080;
extern s32 D_8011A07C;
extern Explosion *D_80121174;
extern s32 D_801206E8;
extern s32 D_8011A060;
extern s32 D_8011A06C;
extern s32 D_8011A068;
extern s32 D_8011A064;
extern s32 D_80115EE4;
extern s32 D_80115EE8;

s32 Math_VectorLength(s32 *v);
s32 Math_RandRange(s32 lo, s32 hi);
void Fx_SpawnDebrisPieces(void *obj, s32 kind, s32 *pos, s32 size);
void *Fx_AcquireSortGroup(s32);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Fx_UsesAltExplosionColor(void *obj);
void Math_SetIdentityMatrix(void *m);

void Fx_SpawnExplosionAt(u8 *obj, s32 *pos, s32 size)
{
    s32 near1;
    s32 close;
    s32 near0;
    s32 vec[3];
    s32 dist;
    s32 kind;
    s16 j;
    s16 i;
    s16 min;
    Explosion *best;
    Explosion *e;
    s16 speed;
    s32 k;
    ExplPiece *pc;
    s16 n;
    s16 ok;

    near1 = D_8005C478 < 0x190;
    near0 = D_8005C470 < 0x190;
    if (D_80059068 < 0x51) {
        do { vec[0] = pos[0] - D_80058C98->pos[0]; } while (0);
        vec[1] = pos[1] - D_80058C98->pos[1];
        vec[2] = pos[2] - D_80058C98->pos[2];
        dist = Math_VectorLength(vec);
        close = dist < 20000;
        if (D_8011E104 != 0) {
            size--;
            dist = 0;
        }
        if (obj != 0) {
            ok = near0; if (ok) { ok = near1; if (ok) { ok = close; if (!ok) if (D_8011E104 == 0) if (D_8011E0E0 == 0) goto alt; } }
            goto norm;
            if (0) {
            alt:
                D_8011A080++;
                Fx_SpawnDebrisPieces(obj, (s16)Math_RandRange(1, 4), pos, (s16)size);
            } else {
            norm:
                D_8011A07C++;
                Fx_SpawnDebrisPieces(obj, (s16)Math_RandRange(0, 2), pos, (s16)size);
            }

        }
        j = 0;
        do {
            min = 0x1F;
            best = 0;
            i = 0;
            do {
                e = (Explosion *)((s32)i * sizeof(Explosion) + (s32)D_80121174);
                if (e->life < min) {
                    min = e->life;
                    best = e;
                }
                i++;
            } while (i < 7);
            best->clear54 = 0;
            k = D_801206E8; D_801206E8 = k + 0x16C;
            best->sortGroup = Fx_AcquireSortGroup(k);
            best->life = 0x1E;
            *(V4 *)best->pos = *(V4 *)pos;
            speed = (s16)j * 15;
            best->vel[0] = Math_RandRange(-0x1000, 0x1000);
            best->vel[1] = Math_RandRange(-0x1000, 0x1000);
            best->vel[2] = Math_RandRange(-0x1000, 0x1000);
            Math_NormalizeVector(best->vel, best->vel);
            speed = speed * 2;
            best->vel[0] = (best->vel[0] * speed) >> 4;
            best->vel[1] = (best->vel[1] * speed) >> 4;
            best->vel[2] = (best->vel[2] * speed) >> 4;
            if (obj != 0) {
                *(M8 *)best->mat = *(M8 *)(obj + 0x10C);
                if (D_8011A060 != 0) {
                    best->color = D_8011A06C;
                } else if (Fx_UsesAltExplosionColor(obj) != 0) {
                    best->color = D_8011A068;
                } else {
                    best->color = D_8011A064;
                }
            } else {
                best->vel[0] = 0;
                best->vel[1] = 0;
                best->vel[2] = 0;
                Math_SetIdentityMatrix(best->mat);
                if (D_8011A060 != 0) {
                    best->color = D_8011A06C;
                } else {
                    best->color = D_8011A064;
                }
            }
            best->size = size + 1;
            best->rot[0] = Math_RandRange(-0x32, 0x32);
            best->rot[1] = Math_RandRange(-0x32, 0x32);
            best->rot[2] = Math_RandRange(-0x32, 0x32);
            pc = best->pieces;
            i = 0;
            best->owner = obj;
            while (i < best->count) {
                vec[0] = Math_RandRange(-0x1000, 0x1000);
                vec[1] = Math_RandRange(-0x1000, 0x1000);
                vec[2] = Math_RandRange(-0x1000, 0x1000);
                Math_NormalizeVector(vec, vec);
                vec[0] = (vec[0] * 2000) >> 12;
                vec[1] = (vec[1] * 2000) >> 12;
                vec[2] = (vec[2] * 2000) >> 12;
                pc->m[0] = vec[0];
                pc->m[1] = vec[1];
                pc->m[2] = vec[2];
                pc->half[0] = pc->m[0] >> 1;
                pc->half[1] = pc->m[1] >> 1;
                pc->half[2] = pc->m[2] >> 1;
                pc->spinAngle = Math_RandRange(0, 0xFFF);
                pc->spinSpeed = Math_RandRange(-0x10, 0x10);
                i++;
                pc++;
            }
            j++;
        } while (j < 1);
        D_80115EE4 = 0xA0A0A0;
        D_80115EE8 = 0xA0A0A0;
    }
}
