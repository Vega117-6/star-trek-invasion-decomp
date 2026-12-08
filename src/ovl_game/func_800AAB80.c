#include "common.h"
/** Ai_OrderAddHullEmitter @ 0x800AAB80 (GAME.OVL) [confirmed]
 * Order 33: registers in the ext+0x9C list (entries of 0x4C, key = object arg1) an emitter on the hull point
 * facing arg1 (Ship_GetHullPointToward), with direction, type, colour and rate from the arguments (arg5 default
 * 10); the list is read by Player_Update.
 */

struct Ship;
struct Target;
#define RAW(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct Emitter {
    struct Ship *owner;
    struct Target *key;
    s32 pos[3];
    s32 pad14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 dir[3];
    s32 pad44;
    struct Emitter *next;
} Emitter;
typedef struct Def { u8 pad[0x9C]; Emitter *emitters; } Def;
typedef struct Ship { Def *def; u8 pad4[0x10]; s32 x; s32 y; s32 z; u8 pad20[0x10C - 0x20]; s32 matrix[1]; } Ship;
typedef struct Pos { u8 pad[0x14]; s32 x; s32 y; s32 z; } Pos;
typedef struct Target { u8 pad[8]; s32 x; s32 y; s32 z; s32 pad14[2]; Pos *pos; } Target;
typedef struct Obj { u8 pad[0x1C]; Ship *ship; } Obj;
typedef struct Order {
    u8 pad0[4];
    Obj *obj;
    Target *target;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 count;
} Order;

extern s32 D_8011D5E0[];
extern struct { s32 v; } D_8011D5E4;
extern struct { s32 v; } D_8011D5E8;
extern s32 D_8011D5F0[];
extern s32 D_8011D5F4[];
extern s32 D_8011D5F8[];
extern s32 D_8011D600[];
extern s32 D_8011D604[];
extern s32 D_8011D608[];

s32 Ai_IsPlacedObjectAlive(Obj *);
void *Mem_Alloc(s32);
void Ship_GetHullPointToward(Ship *, s32 *, s32 *, s32, s32);
void ApplyTransposeMatrixLV(void *, s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_IntPow(s32, s32);
void Ai_FinishOrder(Ship *);

void Ai_OrderAddHullEmitter(Order *order) {
    Obj *obj;
    Target *target;
    Ship *ship;
    Emitter *em, *n;
    s32 *mtx;
    s32 a, c, e, b, d, count;

    count = order->count;
    obj = order->obj;
    target = order->target;
    a = order->a;
    b = order->b;
    c = order->c;
    d = order->d;
    e = order->e;
    if (count == 0) count = 10;
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        ship = obj->ship;
        if (RAW(target, void *, 0x1C) != 0) {
            D_8011D600[0] = RAW(RAW(target, void *, 0x1C), s32, 0x14);
            D_8011D604[0] = RAW(RAW(target, void *, 0x1C), s32, 0x18);
            D_8011D608[0] = RAW(RAW(target, void *, 0x1C), s32, 0x1C);
        } else {
            D_8011D600[0] = target->x;
            D_8011D604[0] = target->y;
            D_8011D608[0] = target->z;
        }
        em = ship->def->emitters;
        while (em != 0) {
            if (em->key == target) break;
            em = em->next;
        }
        if (em == 0) {
            em = Mem_Alloc(0x4C);
            em->key = target;
            em->next = 0;
            if (ship->def->emitters == 0) {
                ship->def->emitters = em;
            } else {
                n = ship->def->emitters;
                while (n->next != 0) n = n->next;
                n->next = em;
            }
        }
        Ship_GetHullPointToward(ship, D_8011D600, D_8011D5E0, 0, 0);
        mtx = ship->matrix;
        ApplyTransposeMatrixLV(mtx, D_8011D5E0, em->pos);
        D_8011D5E0[0] += ship->x;
        D_8011D5E4.v += ship->y;
        D_8011D5E8.v += ship->z;
        D_8011D5F0[0] = D_8011D600[0] - D_8011D5E0[0];
        D_8011D5F4[0] = D_8011D604[0] - D_8011D5E4.v;
        D_8011D5F8[0] = D_8011D608[0] - D_8011D5E8.v;
        Math_NormalizeVector(D_8011D5F0, D_8011D5F0);
        ApplyTransposeMatrixLV(mtx, D_8011D5F0, em->dir);
        em->owner = obj->ship;
        em->f18 = a;
        em->f24 = Math_IntPow(c, 2);
        em->f2C = e;
        em->f30 = count * 3;
        em->f34 = 1;
        em->f28 = (d * 30) / 100;
        em->f1C = Math_IntPow(b, 2);
if (b < 8) {
            em->f20 = 0;
        } else {
            em->f20 = Math_IntPow(b, 2);
        }
        Ai_FinishOrder(ship);
    }
}
