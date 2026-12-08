#include "common.h"
/** Boss_LaunchParasites @ 0x800FFD44 (GAME.OVL) [confirmed]
 * Creates a 'NAV POINT' (800848EC) between two emitters, an AI group (800FDCB0) and a 'Parasite' (80084CF4) for
 * each bit of the parts mask +0x3B.
 */

typedef struct Obj Obj;
typedef struct ObjBody {
    u8 pad0[0x14];
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x2;
    s32 y2;
    s32 z2;
    u8 pad2C[0xFC - 0x2C];
    u32 flagsA;
    u32 flagsB;
} ObjBody;

struct Obj {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[0x1C - 0x14];
    ObjBody *body;
    ObjBody *bx, *by, *bz;
};

typedef struct Group {
    u8 pad0[0x2B];
    u8 count;
} Group;

typedef struct Ship {
    u8 pad0[0x50];
    s32 id;
} Ship;

typedef struct Zone {
    u8 pad0[0x20];
    s32 x0;
    s32 y0;
    s32 z0;
    u8 pad2C[4];
    s32 x1;
    s32 y1;
    s32 z1;
} Zone;

typedef struct Boss {
    u8 pad0[0x3B];
    u8 mask;
} Boss;

typedef struct Order {
    u8 pad0[4];
    Obj *obj;
    s32 target;
    s32 extra;
} Order;

extern s32 D_8006CEE8;
extern s32 D_8006CEF4;
extern Obj *D_8011FCE8[];
extern u16 D_8011FCE4;
extern Ship **D_80115ED4;

extern Obj *Mission_SpawnObjectByTypeName(void *name);
extern Obj *Mission_SpawnObjectAt(void *name, void *pos);
extern u8 *AiGroup_Create(Obj *obj, s32 a, s32 b, s32 c, s32 d, Boss *boss);
extern s32 Math_CountSetBits(s32 mask);
extern s32 AiGroup_AllocMemberSlots(u8 *group, s32 count);
extern void Ai_OrderAttack(Order *order);

void Boss_LaunchParasites(Ship **owner, Boss *boss, Zone *zone) {
    Order order;
    s32 unused[6];
    s32 pos[3];
    Obj *leader;
    ObjBody *body;
    ObjBody *bx, *by, *bz;
    u8 *group;
    s32 bits;
    s32 slot;
    s32 x, y, z;
    u8 *at;
    s32 i;
    Obj *made;
    s32 idx;

    leader = Mission_SpawnObjectByTypeName(&D_8006CEE8);
    *(s32 *)*(void **)((u8 *)boss + 0x48) = (*owner)->id;
    x = zone->x0 + ((zone->x1 - zone->x0) >> 1);
    pos[0] = x;
    pos[1] = zone->y0 + ((zone->y1 - zone->y0) >> 1);
    pos[2] = zone->z0 + ((zone->z1 - zone->z0) >> 1);
    bx = leader->body;
    leader->x = x;
    bx->x1 = x;
    bx->x2 = x;
    y = pos[1];
    by = leader->body;
    leader->y = y;
    by->y1 = y;
    by->y2 = y;
    z = pos[2];
    bz = leader->body;
    leader->z = z;
    bz->z1 = z;
    bz->z2 = z;
    bits = boss->mask;
    group = AiGroup_Create(leader, 0, 2, 0x1E, 1, boss) + 0x54;
    slot = AiGroup_AllocMemberSlots(group, Math_CountSetBits(bits));
    if (bits != 0) {
        i = 0;
        do {
            if (bits & 1) {
                made = Mission_SpawnObjectAt(&D_8006CEF4, (u8 *)zone + i * 0x10);
                idx = slot;
                slot += 1;
                D_8011FCE8[idx & 0xFFFF] = made;
                body = (D_8011FCE8 - 1)[slot & 0xFFFF]->body;
                if (body != 0) {
                    body->flagsB |= 0x80000000;
                    body->flagsA &= 0xF7FFFFFF;
                }
                group[0x2B]++;
                D_8011FCE4++;
            }
            bits >>= 1;
            i++;
        } while (bits != 0);
    }
    D_8011FCE8[slot & 0xFFFF] = 0;
    order.obj = leader;
    order.target = (*D_80115ED4)->id;
    order.extra = 0;
    Ai_OrderAttack(&order);
}
