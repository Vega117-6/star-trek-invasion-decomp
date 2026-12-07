#include "common.h"

typedef struct { u8 pad[0xC]; s16 unkC; s16 unkE; u8 pad2[0x34]; } ShipType;
extern ShipType *D_8011C2FC;
typedef struct { u8 pad[0x1A]; u8 type; } ShipDef;
typedef struct { u8 pad[0x50]; ShipDef *def; } ShipInfo;
typedef struct { ShipInfo *info; u8 pad[0x34]; s32 unk38; s32 unk3C; } Ship;
void func_800F6EBC(Ship *s) {
    ShipType *t = &D_8011C2FC[s->info->def->type];
    s->unk3C += t->unkE >> 1;
}
