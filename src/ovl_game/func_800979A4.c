/** Mission_SpawnShip @ 0x800979A4 (GAME.OVL) [confirmed]
 * param_1 = object record 0x24 (+8 pos, +0x14/+0x16/+0x18 angles, +0x1a type), idempotent (if +0x1c exists
 * returns it): Ship_Create (model 0 for categories 2/4; 2 for mine 0xc), copies from type +0x8->ent+0xd,
 * +0xc->+0x38, +0xe->+0x3c, +0x10->(ent+0)+0x30; flags ent+0xfc/+0x100, orders, Asteroid_HandleNamedObject.
 */
#include "common.h"

typedef struct ShipType {
    char *name;
    u8 pad4[4];
    u16 shift;
    s16 kind;
    s16 offC;
    s16 offE;
    s32 field10;
    u8 pad14[0xC];
    u8 flags20;
    u8 pad21[0xC];
    u8 field2D;
    u8 pad2E[4];
    s16 field32;
    u8 pad34[0x10];
} ShipType;

typedef struct ShipBody {
    u8 pad0[0x26];
    s8 b26;
    s8 b27;
    u8 pad28[8];
    s32 f30;
    u8 pad34[0x1C];
    void *owner;
    u8 pad54[0x1A];
    s16 s6E;
    u8 pad70[0x58];
    s16 sC8;
    u8 padCA[0xF];
    u8 bD9;
    s16 sDA;
    u8 padDC[0x68];
    s16 s144;
    s16 s146;
    u8 pad148[2];
    s8 b14A;
    u8 pad14B;
    s32 f14C;
} ShipBody;

typedef struct Ship {
    ShipBody *body;
    u8 pad4[9];
    s8 shift;
    u8 padE[0x2A];
    s32 f38;
    s32 f3C;
    u8 pad40[0xC];
    void *onDestroy;
    void *onFree;
    u8 pad54[0xA4];
    s32 f_F8;
    u32 flags;
    s32 flags2;
    u8 pad104[8];
    u8 matrix[0x54];
    s16 cls;
} Ship;

typedef struct ShipClassEntry {
    u8 pad0[0x12];
    s16 used;
    u8 pad14[0];
} ShipClassEntry;

typedef struct ShipClass {
    u8 pad0[0x2A];
    s16 hp;
    u8 pad2C[0xA];
    s16 count;
    u8 pad38[4];
    u8 *entries;
    u8 pad40[0x24];
} ShipClass;

typedef struct MissionShip {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rotX;
    u16 rotY;
    u16 rotZ;
    u8 type;
    u8 pad1B;
    Ship *ship;
    u8 flags20;
} MissionShip;

int abs(int);
s32 Mission_FindModel(char *name);
Ship *Ship_Create(s32 model, s32 x, s32 y, s32 z, s32 mode);
void Math_RotateMatrixYXZ(void *m, u16 a, u16 b, u16 c);
void Ai_InitOrderQueue(Ship *s);
void Obj_SetupEngineMeshes(Ship *s);
void Asteroid_HandleNamedObject(MissionShip *m);
void Ship_Destroy(void);
void Ship_OnDestroyed(void);
void Ship_OnFighterDestroyed(void);
extern ShipClass D_8005C9B0[];
extern Ship *D_8011E544;
extern ShipType *g_ShipTypes;

Ship *Mission_SpawnShip(MissionShip *m) {
    ShipType *t;
    Ship *s;
    s32 model;
    s32 mode;
    s32 hp;
    s32 n;
    s16 cnt;
    s16 j;
    u8 *e;
    ShipClass *c;
    s32 x;

    if (m->ship == 0) {
        t = &g_ShipTypes[m->type];
        if (t->kind == 4) {
            model = 0;
        } else if (t->kind == 2) {
            model = 0;
        } else {
            model = Mission_FindModel(t->name);
        }
        mode = 1;
        if (t->kind == 0xC) {
            mode = 2;
        }
        s = Ship_Create(model, m->x, m->y, m->z, mode);
        m->ship = s;
        Math_RotateMatrixYXZ(s->matrix, m->rotX, m->rotY, m->rotZ);
        s->flags |= 0x80018084;
        if (t->field32 != 0) {
            s->flags |= 0x2000;
        }
        if (t->flags20 & 8) {
            s->flags |= 0x4000;
        }
        if (t->flags20 & 0x10) {
            s->flags |= 0x100000;
        }
        s->shift = t->shift;
        s->f3C = t->offE;
        s->f38 = t->offC;
        s->body->sC8 = m->type;
        s->body->f30 = t->field10;
        s->body->sDA = 0;
        s->body->s144 = 0;
        s->body->s146 = 0;
        s->body->f14C = 0;
        s->body->b14A = 0;
        s->body->bD9 = 0xFF;
        if (s->shift < 2) {
            s->onFree = Ship_OnFighterDestroyed;
        } else {
            s->onFree = Ship_OnDestroyed;
        }
        s->onDestroy = Ship_Destroy;
        Ai_InitOrderQueue(s);
        s->body->owner = m;
        Obj_SetupEngineMeshes(s);
        if (s->flags & 0x4000) {
            s->flags |= 0x8000000;
        }
        hp = D_8005C9B0[s->cls].hp;
        s->f_F8 = hp;
        if (s->shift >= 0) {
            s->f_F8 = hp << s->shift;
        } else {
            x = hp >> abs(s->shift);
            s->f_F8 = x - (x >> 3);
        }
        s->body->b26 = 0;
        s->body->b27 = 0;
        Asteroid_HandleNamedObject(m);
        m->flags20 |= 4;
        if (m->flags20 & 1) {
            m->flags20 ^= 1;
        }
        if (s != D_8011E544) {
            c = &D_8005C9B0[s->cls];
            cnt = c->count;
            e = c->entries;
            for (j = 0; j < cnt; j++) {
                if (*(s16 *)(e + 0x12) == 0) {
                    s->flags2 |= 2;
                    break;
                }
                e += 0x14;
            }
        } else {
            s->flags2 &= ~2;
        }
        s->body->s6E = g_ShipTypes[m->type].field2D;
        return s;
    }
    return m->ship;
}
