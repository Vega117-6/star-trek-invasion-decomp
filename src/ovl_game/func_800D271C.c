/** Borg_UpdateCoreExplosions @ 0x800D271C (GAME.OVL) [confirmed]
 * Callback +0x48 installed by 800d283c on ship +0x5c4: with probability 1/4 takes a random vertex of the model,
 * transforms it with ApplyMatrix and shift of scale +0xD, and calls Fx_SpawnExplosionAt(0,pos,2).
 */
#include "common.h"

typedef struct CoreExplosionTable {
    u8 *vertices;
    u8 pad04[4];
    s16 count;
} CoreExplosionTable;

typedef struct CoreExplosionC {
    CoreExplosionTable *table;
} CoreExplosionC;

typedef struct CoreExplosionB {
    u8 pad00[8];
    CoreExplosionC *c;
} CoreExplosionB;

typedef struct CoreExplosionA {
    u8 pad00[4];
    CoreExplosionB *b;
} CoreExplosionA;

typedef struct CoreExplosionRoot {
    u8 pad00[0x2C];
    CoreExplosionA *a;
} CoreExplosionRoot;

typedef struct CoreExplosionSlot {
    CoreExplosionRoot *root;
    u8 pad04[0x64 - 4];
} CoreExplosionSlot;

typedef struct CoreExplosionObj {
    u8 pad00[0x0D];
    s8 field0D;
    u8 pad0E[0x14 - 0x0E];
    s32 field14;
    s32 field18;
    s32 field1C;
    u8 pad20[0x10C - 0x20];
    u8 matrix[0x160 - 0x10C];
    s16 field160;
} CoreExplosionObj;

extern s32 Math_RandRange(s32 min, s32 max);
extern void ApplyMatrix(void *matrix, void *vec, s32 *out);
extern void Fx_SpawnExplosionAt(s32 unused, s32 *pos, s32 kind, s32 z);
extern CoreExplosionSlot D_8005C9C4[];

void Borg_UpdateCoreExplosions(CoreExplosionObj *obj) {
    s32 pos[3];
    CoreExplosionTable *table;
    s32 index;

    if (Math_RandRange(0, 3) == 0) {
        table = D_8005C9C4[obj->field160].root->a->b->c->table;
        index = Math_RandRange(0, table->count - 1);
        ApplyMatrix(obj->matrix, table->vertices + index * 8, pos);
        pos[0] <<= obj->field0D;
        pos[1] <<= obj->field0D;
        pos[2] <<= obj->field0D;
        pos[0] += obj->field14;
        pos[1] += obj->field18;
        pos[2] += obj->field1C;
        Fx_SpawnExplosionAt(0, pos, 2, pos[2]);
    }
}
