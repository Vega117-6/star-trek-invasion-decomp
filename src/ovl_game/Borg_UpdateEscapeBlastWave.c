#include "common.h"
/** Borg_UpdateEscapeBlastWave @ 0x80108550 (GAME.OVL) [confirmed]
 * Explosion front along nodes 2..0x30 of exit tube BGTUEX: advances along +0x110/+0x116/+0x11C, nearby
 * explosions, within 40000 of the player Ship_ApplyDamage 10000 (lethal, even with 80058DEE), within 80000
 * flash, vibration every 30.
 */

typedef struct { s32 x, y, z, w; } Vec4;
typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x38 - 0x20];
    s32 shieldA, shieldB;
} Ship;
typedef struct Obj Obj;
struct Obj {
    u8 pad0[0xD];
    s8 flag;
    u8 pad1[0x14 - 0xE];
    s32 x, y, z;
    u8 pad2[0x48 - 0x20];
    void (*onTick)(Obj *);
    void (*onDone)(Obj *);
    u8 pad3[0x54 - 0x50];
    s32 phase;
    s32 phaseEnd;
    s32 counter;
    s32 f60;
    s32 f64;
    u8 pad4[0xAC - 0x68];
    s32 targetX, targetY, targetZ;
    s32 timer;
    u8 pad6[0x110 - 0xBC];
    s16 dirX;
    u8 pad7[0x116 - 0x112];
    s16 dirY;
    u8 pad8[0x11C - 0x118];
    s16 dirZ;
};
typedef struct Game {
    u8 pad0[0x5C0];
    s32 node;
    u8 pad1[0x678 - 0x5C4];
    s32 escapeState;
} Game;

extern Vec4 D_8006CF38;
extern s16 D_8005BD5A[];
extern s32 D_8011FD98;
extern s32 g_FrameCounter;
extern Game *D_80117144;
extern Ship *g_PlayerShips;
extern u16 D_8011DDB2;
extern s16 D_80058DEE[];

extern void Pad_SetVibration(s32 pad, s32 a, s32 b, s32 c);
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Borg_AlignToExitWaypoint(Obj *obj);
extern void Borg_UpdateExitBlastAftermath(Obj *obj);
extern void Borg_UpdateSecondaryEscapeBlast(Obj *obj);
extern void Model_NodeToWorld(s32 node, Vec4 *in, s32 id, s32 *out);
extern Obj *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Borg_SpawnEscapeExplosion(Obj *obj, s32 n);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Fx_SpawnWhiteFlash(s32 *pos, s32 n);
extern void Ship_ApplyDamage(Ship *ship, s32 a, s32 *pos, Vec4 *dir, s32 d1, s32 d2, s32 d3);
extern void Fx_AddScreenFlash(s32 a, s32 b, s32 c);

void Borg_UpdateEscapeBlastWave(Obj *obj) {
    Vec4 a;
    Vec4 b;
    s32 k;
    s32 v;
    s32 c;
    s32 mod;
    s32 dist;
    s32 s1;
    Obj *o;

    a = D_8006CF38;
    b = D_8006CF38;
    obj->timer--;
    if (obj->timer <= 0) {
        Pad_SetVibration(0, 1, 0x7D, 0x1E);
        obj->timer = 30;
    }
    if (D_8005BD5A[0] == 2) {
        v = D_8011FD98;
        c = obj->counter;
        k = v >> 8; k -= v >> 11; k += c;
    } else {
        v = D_8011FD98;
        c = obj->counter;
        k = v >> 8; k -= v >> 10; k += c;
    }
    obj->x += (obj->dirX * k) >> 12;
    obj->y += (obj->dirY * k) >> 12;
    obj->z += (obj->dirZ * k) >> 12;
    if (D_8005BD5A[0] == 2) {
        mod = 7;
    } else {
        mod = 10;
    }
    if (g_FrameCounter % mod == 0) {
        obj->counter += 3;
    }
    dist = Math_ApproxDistance3(obj->x - obj->targetX, obj->y - obj->targetY, obj->z - obj->targetZ);
    if (dist < 0x1B58) {
        if (obj->phaseEnd == 0x30 || D_80117144->escapeState == 1) {
            obj->onTick = Borg_UpdateExitBlastAftermath;
            obj->timer = 300;
            obj->phase = 0x2F;
            obj->phaseEnd = 0x30;
            Borg_AlignToExitWaypoint(obj);
            Model_NodeToWorld(D_80117144->node, &a, 0x30, &obj->x);
            a.x = (obj->dirX * 80000) >> 12;
            a.y = (obj->dirY * 80000) >> 12;
            a.z = (obj->dirZ * 80000) >> 12;
            obj->x += a.x;
            obj->y += a.y;
            obj->z += a.z;
        } else {
            obj->phase++;
            obj->phaseEnd++;
        }
        s1 = obj->phase;
        if (s1 == 5) {
            o = Obj_Create(0, 0, 0, 0, 1);
            o->onTick = Borg_UpdateSecondaryEscapeBlast;
            o->phase = s1;
            o->phaseEnd = 0x31;
            k = obj->counter;
            o->f64 = 800;
            o->f60 = 0;
            o->flag = 1;
            o->counter = k;
            Borg_AlignToExitWaypoint(o);
        }
        if (obj->phase != 0x2F || obj->phaseEnd != 0x30) {
            Borg_AlignToExitWaypoint(obj);
        }
    }
    if ((u16)(D_8011DDB2 - 0x31) >= 6) {
        if ((g_FrameCounter & 7) != 0) {
            Borg_SpawnEscapeExplosion(obj, 1);
        }
        if (Math_RandRange(0, 30) == 0) {
            Fx_SpawnWhiteFlash(&obj->x, 2);
        }
        dist = Math_ApproxDistance3(g_PlayerShips->x - obj->x, g_PlayerShips->y - obj->y, g_PlayerShips->z - obj->z);
        if (dist <= 0x9C3F) {
            if (D_80058DEE[0] != 0) {
                D_80058DEE[0] = 0;
                obj->counter = 0;
                g_PlayerShips->shieldA = 10;
                g_PlayerShips->shieldB = 10;
                Ship_ApplyDamage(g_PlayerShips, 0, &g_PlayerShips->x, &b, 10000, 10000, 0);
                D_80058DEE[0] = 1;
            } else {
                obj->counter = 0;
                g_PlayerShips->shieldA = 10;
                g_PlayerShips->shieldB = 10;
                Ship_ApplyDamage(g_PlayerShips, 0, &g_PlayerShips->x, &b, 10000, 10000, 0);
            }
            obj->onDone(obj);
        } else if (dist <= 0x1387F) {
            Fx_AddScreenFlash(7, 5, 0);
        }
    }
}
